/* alphaBeta2Parallel.cc
 */
#ifdef OSL_SMP

#include "osl/search/alphaBeta2Parallel.h"
#include "osl/search/simpleHashTable.h"
#include <iostream>
#include <bitset>

osl::AtomicCounter osl::search::current_splits;

struct SharedID
{
  osl::LightMutex mutex;
  uint64_t shared_available;
  int cur;
  
  SharedID() : shared_available(~static_cast<uint64_t>(1)), cur(1)
  {
  }
  ~SharedID() 
  {
#ifndef NDEBUG
    assert(shared_available == ~static_cast<uint64_t>(1));
#endif
  }
  /** @return 0..63 id, -1 otherwise*/
  int getId()
  {
#ifndef SHARED_ID
    return 0;
#endif
    osl::LightMutex::scoped_lock lk(mutex);
    if (shared_available) {
      for (int i=cur; i<cur+64; ++i) {
	const int id = i % 64;
	if (shared_available & (static_cast<uint64_t>(1) << id)) {
	  shared_available &= ~(static_cast<uint64_t>(1) << id);
	  cur = (id+1) % 64;
	  return id;
	}
      }
    }
    std::cerr << "ran out shared\n";
    return -1;
  }
  void freeId(int id)
  {
#ifndef SHARED_ID
    return;
#endif
    if (id < 0)
      return;
    assert(id >= 0 && id < 64);
    osl::LightMutex::scoped_lock lk(mutex);
    shared_available |= (static_cast<uint64_t>(1) << id);
  }
};
static SharedID shared_id;

#  ifdef SPLIT_STAT
osl::AtomicCounter osl::search::total_splits;
osl::AtomicCounter osl::search::cancelled_splits;
osl::AtomicCounter osl::search::parallel_abort;
#  endif

osl::LightMutex osl::search::AlphaBeta2Tree::Shared::all_mutex;
osl::FixedCapacityVector<osl::search::AlphaBeta2Tree::Shared*, 128> osl::search::AlphaBeta2Tree::Shared::all_shared;

/* ------------------------------------------------------------------------- */

osl::search::AlphaBeta2Tree::
Shared::Shared(const AlphaBeta2Tree& s, Worker *wo,
       const MoveLogProbVector& m, size_t start,
       int v, MoveLogProb b, Window w, 
       const NodeProperty& p) // root
  : searcher(s), moves(&m), index(start), num_working(0), 
    best_value(v), best_move(b), window(w), 
    node_count(0), stopped(false), stopped_by_stopnow(false),
    property(p),
    my_id(shared_id.getId()), try_more_split(true), main_worker(wo)
{
  assert(w.isConsistent());
  if (validId())
    searcher.blocking |= (static_cast<uint64_t>(1) << main_worker->threadId());
#ifdef REMEMBER_ALL_SHARED
  LightMutex::scoped_lock lk(all_mutex);
  all_shared.push_back(this);
#endif
}

osl::search::AlphaBeta2Tree::
Shared::Shared(const AlphaBeta2Tree& s, Worker *wo, int tried,
       int v, MoveLogProb b, Window w, const NodeProperty& p) // not root
  : searcher(s), moves(0), index(tried), num_working(0), 
    best_value(v), best_move(b), window(w), 
    node_count(0), stopped(false), stopped_by_stopnow(false),
    property(p),
    my_id(shared_id.getId()), try_more_split(true), main_worker(wo)
{
  if (validId())
    searcher.blocking |= static_cast<uint64_t>(1) << main_worker->threadId();
  assert(w.isConsistent());
#ifdef REMEMBER_ALL_SHARED
  LightMutex::scoped_lock lk(all_mutex);
  all_shared.push_back(this);
#endif
}

osl::search::AlphaBeta2Tree::
Shared::~Shared() 
{
  shared_id.freeId(my_id);
#ifdef REMEMBER_ALL_SHARED
  LightMutex::scoped_lock lk(all_mutex);
  all_shared.erase(this);
#endif
}

void osl::search::AlphaBeta2Tree::
Shared::pop_back_all()
{
  int decreased = 0;
  LightMutex::scoped_lock lk(mutex);
  for (list_t::iterator p=splits.begin(); p!=splits.end(); ++p) {
    if (boost::shared_ptr<JobContent> q = p->second.lock()) {
      assert(q.get());
      if (p->first->pop_back_job(q.get())) {
#ifdef SPLIT_STAT
	cancelled_splits.inc();
#endif
	++decreased;
      }
    }
  }
  decNumWorking(decreased);
}

template <osl::Player P>
void osl::search::AlphaBeta2Tree::
Shared::trySplit(Worker *worker, const boost::shared_ptr<Shared>& shared)
{
  if (! try_more_split)
    return;
#ifdef DELAY_SPLIT
  {
    LightMutex::scoped_lock lk(mutex);
    if (splits.size() >= index)
      return;
  }
#endif
#ifndef OSL_SMP_SPLIT1
  Worker *target;
  if (! parallelSearch.hasWaiting(searcher.blocking, target))
    return;
  
  // clone job
  boost::shared_ptr<JobContent> next_split = makeSplit<P>(worker, shared);
  if (! next_split) {
    assert(stopped);
    if (stopped) {
      shared->decNumWorking();
      return;
    }
  } else {
    Job job(next_split);
    worker->push_back(job);
  }
  if (target) {
    target->block_condition.notify_one();
  }
#endif
}

void osl::search::AlphaBeta2Tree::
Shared::report_all() 
{
  LightMutex::scoped_lock lk(all_mutex);
  std::cerr << "*** shared ***\n";
  for (size_t i=0; i<all_shared.size(); ++i) {      
    const Shared& s = *all_shared[i];
    std::cerr << "shared " << i << " "<< s.my_id
	      << " " << std::bitset<64>(s.searcher.blocking) 
	      << " " << (s.stopped ? "STOPPED" : "")
	      << " " << (s.stopped_by_stopnow ? "!!" : "");
    s.searcher.history().dump();
  }
}

void osl::search::AlphaBeta2Tree::
Shared::dump()
{
  std::cerr << " id " << my_id << " eld " 
	    << (eldest.getContent() ? eldest.getContent()->id() : -1)
	    << " ";
  if (eldest.getContent())
    eldest.getContent()->dump();
}
  

/* ------------------------------------------------------------------------- */

template <osl::Player Turn>
void osl::search::AlphaBeta2Tree::
SearchJob<Turn>::operator()()
{
  if ((shared->searcher.blocking & (static_cast<uint64_t>(1) << getWorker()->threadId()))
      == 0) {
    shared->siblings |= (static_cast<uint64_t>(1) << getWorker()->threadId());
  }
    
  {
    assert(getWorker() == parallelSearch.getWorker());
    Job m = getWorker()->getCurrentJob();
    assert(! m.isNull());
    assert(id()== m.getContent()->id());
  }
  checkmate_t *my_checkmate = this->checkmate_holder->clone(getWorker());
  this->searcher.setCheckmateSearcher(my_checkmate, getWorker());

  try {
    if (this->is_root) {
      this->searcher.template examineMovesRootPar<Turn>
	(this->shared);
    } else {
      this->searcher.template examineMovesOther<Turn>
	(this->shared);
    }
  }
  catch (StopNow&){
  }
  catch (...) {
    this->shared->node_count += this->searcher.nodeCount();
    this->shared->decNumWorking();
    this->shared->searcher.mpn.merge(this->searcher.mpn);
    this->shared->searcher.mpn_cut.merge(this->searcher.mpn_cut);
    this->shared->searcher.alpha_update.merge(this->searcher.alpha_update);
    this->shared->searcher.last_alpha_update.merge(this->searcher.last_alpha_update);
    this->shared->searcher.ext.merge(this->searcher.ext);
    this->shared->searcher.ext_limit.merge(this->searcher.ext_limit);
    setFinished(true);
    throw;
  }
  {
    LightMutex::scoped_lock lk(this->shared->mutex);
    this->shared->node_count += this->searcher.nodeCount();
    this->shared->searcher.mpn.merge(this->searcher.mpn);
    this->shared->searcher.mpn_cut.merge(this->searcher.mpn_cut);
    this->shared->searcher.alpha_update.merge(this->searcher.alpha_update);
    this->shared->searcher.last_alpha_update.merge(this->searcher.last_alpha_update);
    this->shared->searcher.ext.merge(this->searcher.ext);
    this->shared->searcher.ext_limit.merge(this->searcher.ext_limit);
  }
  this->shared->decNumWorking();
  setFinished(true);    
}

template <osl::Player Turn>
osl::AtomicCounter  osl::search::AlphaBeta2Tree::SearchJob<Turn>::counter;

template <osl::Player P>
const boost::shared_ptr<osl::search::AlphaBeta2Tree::SearchJob<P> > osl::search::AlphaBeta2Tree::
Shared::makeSplit(Worker *worker, const boost::shared_ptr<Shared>& shared)
{
  LightMutex::scoped_lock lk(mutex);
  if (stopped)
    return boost::shared_ptr<osl::search::AlphaBeta2Tree::SearchJob<P> >();

  boost::shared_ptr<SearchJob<P> >  
    next_split(new SearchJob<P>(searcher, /* *this */ shared, splits.size()+1));

  if (eldest.isNull())
    eldest = Job(next_split);
  else
    eldest.addChildJob(next_split);
  incNumWorking();
  splits.push_front(std::make_pair(worker, next_split));
  if ((int)splits.size() >= std::min(max_splits_per_node, parallelSearch.numCpus()))
    try_more_split = false;
  return next_split;
}

namespace osl
{
  namespace search
  {
    struct BlockingLock
    {
      Worker *worker;
      BlockingLock(Worker *w, uint64_t me, uint64_t sibling) : worker(w)
      {
	worker->setWaitingBlock(me, sibling);
      }
      ~BlockingLock() 
      {
	worker->resetWaitingBlock();	
      }
    };
  }
}

void osl::search::AlphaBeta2Tree::
Shared::doAnotherJob(SearchState2 *searcher, Worker *worker) 
{
  DecActiveHelper dec_lock(parallelSearch);
  BlockingLock lk(worker, this->searcher.blocking, siblings);
  while (this->numWorking() > 0) {
    searcher->testTimeOut();
    Job another_job;
    try {
      {
	boost::mutex::scoped_lock lk(worker->block_mutex);
	if (this->num_working > 0) {
	  worker->block_condition.wait(lk);
	  if (this->num_working <= 0)
	    return;
	}
      }
      searcher->testTimeOut();
      // another_job=parallelSearch.getJobNonBlock(worker);
      another_job=parallelSearch.getJobNonBlock(worker, this->searcher.blocking, siblings);
    } catch (StopNow&) {
      stopNowShared();
      return;
    }
    if (another_job.isNull()) {
      boost::thread::yield();
      continue;
    }
    try{
#if 0
      std::cerr << "wait "; this->searcher.history().dump();
      std::cerr << std::bitset<64>(this->searcher.blocking) << "\n";
      const AlphaBeta2Tree& s2 = dynamic_cast<SearchJobData*>(another_job.getContent())->searcher;
      std::cerr << "help "; s2.history().dump();
      std::cerr << std::bitset<64>(s2.blocking) << "\n";
#endif
      SetCurrentJobLock lk(*worker,another_job);
      IncActiveHelper inc_lock(parallelSearch);
      another_job();
    } catch (StopNow& e) {
      std::cerr << "ignore StopNow  "
		<< &another_job << "\n";
    }
  }
}

/* ------------------------------------------------------------------------- */

template <osl::Player P>
void osl::search::
AlphaBeta2Tree::testMoveRoot(Shared& shared, const MoveLogProb& m)
{
  testTimeOut();
  if (shared.stopped) {
    std::cerr << "root shared stopped\n";
    return;
  }
  
  Window w;
  {
    LightMutex::scoped_lock lk(shared.mutex);
    w = shared.window;
    assert(w.isConsistent());
  }
  const int result = alphaBetaSearch<P>(m, w, false);

  bool show_pv = false;
  {
    LightMutex::scoped_lock lk(shared.mutex);
    if (eval::betterThan(P, result, shared.best_value)) {
      assert(shared.window.isConsistent());
      shared.window.alpha(P) = result + EvalTraits<P>::delta;
      shared.best_move = m;
      shared.best_value = result;
      show_pv = true;
      if (eval::betterThan(P, result, w.beta(P))) {
	shared.stopNowInLock();
	parallel_abort.inc();
      } else {
	assert(shared.window.isConsistent());
      }
    }
  }  
  if (show_pv && table->isVerbose()) {
    showPV(std::cerr, result, m.getMove());
  }
}

template <osl::Player P>
void osl::search::AlphaBeta2Tree::
examineMovesRootPar(const MoveLogProbVector& moves, size_t start, Window window,
		    MoveLogProb& best_move, int& best_value)
{
  if (moves.size() - start <= 1) {
    examineMovesRoot<P>(moves, start, window, best_move, best_value);
    return;
  }

  NodeProperty property = { 0, true, false };
  
  Worker *worker = getWorker();
  boost::shared_ptr<Shared> shared
    (new Shared(*this, worker, moves, start, best_value, best_move, window, property));
  Shared::FreeEldest hook(shared);
  if (! shared->validId()) {
    // failed
    examineMovesRoot<P>(moves, start, window, best_move, best_value);
    return;
  }

  boost::shared_ptr<SearchJob<P> > my_split = shared->makeSplit<P>(worker, shared);
  if (shared->stopped) {
    std::cerr << "split abort\n";
    return;
  }
  assert(my_split);
  {
    Job current_job = worker->getCurrentJob();
#ifndef NDEBUG
    assert(shared->eldest.getContent() == my_split.get());
#endif
    current_job.addChildJob(my_split);
  }
  Job job(my_split);
  assert(! job.isNull());
  try {
    {
      // do it myself worker->push_back(job);
      SetCurrentJobLock lk(*worker,job);
      ExitNullJobLock lkj(my_split);
      job.setWorker(worker);
      my_split->operator()();
#ifdef ONE_THREAD_PER_PROC
      shared->doAnotherJob(this, worker);
#else
# error "not supported"
#endif
    }
  }
  catch (...) {
    // timeout?
    std::cerr << "break worker root " << worker->threadId() << "\n";
  }
  LightMutex::scoped_lock lk(shared->mutex);
  best_value = shared->best_value;
  best_move = shared->best_move;
  node_count += shared->node_count;
  mpn.merge(shared->searcher.mpn);
  mpn_cut.merge(shared->searcher.mpn_cut);
  alpha_update.merge(shared->searcher.alpha_update);
  last_alpha_update.merge(shared->searcher.last_alpha_update);
  ext.merge(shared->searcher.ext);
  ext_limit.merge(shared->searcher.ext_limit);
}

template <osl::Player P>
void osl::search::AlphaBeta2Tree::
examineMovesRootPar(const boost::shared_ptr<Shared>& shared)
{
  Worker *worker = getWorker();
  for (MoveLogProb m = shared->nextMove<P>().first; m.validMove() && !shared->stopped; 
       m = shared->nextMove<P>().first) {
    try {
      shared->trySplit<P>(worker, shared);
      testMoveRoot<P>(*shared, m);
    }
    catch (std::exception& e) {
      std::cerr << "caught " << e.what() << " at root\n";
      shared->stopped = true;
      break;
    }
    catch (...) {
      std::cerr << "caught something at root\n";
      shared->stopped = true;
      break;
    }
  }
  // cut or no more moves to search
  shared->pop_back_all();
}

template <osl::Player P>
bool osl::search::
AlphaBeta2Tree::testMoveOther(Shared& shared, const MoveLogProb& m, size_t index,
			  bool in_pv)
{
  if (shared.stopped)
    return false;

  Window w;
  {
    LightMutex::scoped_lock lk(shared.mutex);
    w = shared.window;
    assert(w.isConsistent() || shared.stopped);
  }
  if (shared.stopped)
    return false;
  const int result = alphaBetaSearch<P>(m, w, in_pv);
  if (shared.stopped)
    return false;

  LightMutex::scoped_lock lk(shared.mutex);
  if (eval::betterThan(P, result, shared.best_value)) {
    shared.window.alpha(P) = result + EvalTraits<P>::delta;
    shared.best_move = m;
    shared.best_value = result;
    shared.alpha_update++;
    shared.last_alpha_update = index;
    if (eval::betterThan(P, result, w.beta(P))) {
      shared.stopNowInLock();
      parallel_abort.inc();
      return true;
    }
    else {
      assert(shared.window.isConsistent());
    }
  }  
  return false;
}

template <osl::Player P>
bool osl::search::AlphaBeta2Tree::
examineMovesOther(Window& w, MoveLogProb& best_move, int& best_value, 
		  int& tried_moves, int& alpha_update, int& last_alpha_update)
{
  assert(w.isConsistent());
  const bool in_pv = ! w.null();  
  const int priority = root_limit - curLimit() + tried_moves;
  NodeProperty property = { priority, false, in_pv && ! best_move.validMove() };  
  Worker *worker = getWorker();
  boost::shared_ptr<Shared> shared
    (new Shared(*this, worker, tried_moves, best_value, best_move, w, property));
  Shared::FreeEldest hook(shared);

  if (! shared->validId())
    throw SplitFailed();
#if 0 && (defined OSL_SMP_SPLIT1)
  // split but execute in the same thread
  boost::shared_ptr<SearchJob<P> >  
    next_split(new SearchJob<P>(*this, shared, 1));
  Job job(next_split);
  job.setWorker(getWorker());
  job();
#else
  // real split
  boost::shared_ptr<SearchJob<P> > my_split = shared->makeSplit<P>(worker, shared);
  if (shared->stopped)
    return false;
  assert(my_split);
  Job job(my_split);
  {
    Job current_job = worker->getCurrentJob();
#ifndef NDEBUG
    assert(shared->eldest.getContent() == my_split.get());
#endif
    current_job.addChildJob(my_split);
  }

  try {
    {
      // do it myself instead of worker->push_back(job);
      SetCurrentJobLock lk(*worker,job);
      ExitNullJobLock lkj(my_split);
      job.setWorker(worker);
      job();
      // wait result here
#ifdef ONE_THREAD_PER_PROC
      shared->doAnotherJob(this, worker);
#else
#  error "not supported"
#endif
    }
  }
  catch (StopNow&) {
    // job stopped
  }
  catch (std::exception& e) {
    std::cerr << "break worker " << worker->threadId() 
	      << " " << e.what() << "\n";
    throw;
  }
  catch (...) {
    std::cerr << "break worker " << worker->threadId() << "\n";
    throw;
  }
#endif
  testTimeOut();
  
  LightMutex::scoped_lock lk(shared->mutex);
  best_value = shared->best_value;
  best_move = shared->best_move;
  w = shared->window;
  tried_moves = shared->index;
  alpha_update += shared->alpha_update;
  last_alpha_update = shared->last_alpha_update;
  node_count += shared->node_count;
  return EvalTraits<P>::betterThan(best_value, w.beta(P));
}

template <osl::Player P>
void osl::search::AlphaBeta2Tree::
examineMovesOther(const boost::shared_ptr<Shared>& shared) 
{
  bool cut = false;
  Worker *worker = getWorker();
  for (std::pair<MoveLogProb,size_t> m = shared->nextMove<P>(); m.first.validMove() && !shared->stopped; 
       m = shared->nextMove<P>()) {
    bool in_pv = shared->property.in_pv;
    if (in_pv) {
      in_pv = ! shared->best_move.validMove();
    }
    try {
      shared->trySplit<P>(worker, shared);
      const bool cut_by_move =
	testMoveOther<P>(*shared, m.first, m.second, in_pv);
      if (cut_by_move) {
	cut = true;
	break;
      }
    }
    catch (StopNow& e) {
      shared->stopped = true;
      break;
    }
  }
  // cut or no more moves to search
  shared->pop_back_all();
}

namespace osl
{
  namespace search
  {
    template 
    bool AlphaBeta2Tree::examineMovesOther<BLACK>(Window&, MoveLogProb&, int&, int&, int&, int&);
    template 
    bool AlphaBeta2Tree::examineMovesOther<WHITE>(Window&, MoveLogProb&, int&, int&, int&, int&);

    template
    void AlphaBeta2Tree::examineMovesRootPar<BLACK>(const MoveLogProbVector&, size_t, Window, MoveLogProb&, int&);
    template
    void AlphaBeta2Tree::examineMovesRootPar<WHITE>(const MoveLogProbVector&, size_t, Window, MoveLogProb&, int&);
  }
}

#endif /* OSL_SMP */
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
