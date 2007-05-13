#ifndef _ALPHABETA_TCC
#define _ALPHABETA_TCC

#include "osl/search/alphaBeta2.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/search/searchMoveVector.h"
#include "osl/search/simpleHashTable.h"
#include "osl/search/dominanceCheck.h"
#include "osl/search/moveGenerator.h"
#include "osl/search/realizationProbability.h"
#include "osl/search/quiescenceSearch2.h"
#include "osl/search/realizationProbability.h"
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/record/csa.h"
#include "osl/move_classifier/pawnDropCheckmate.h"
#include "osl/move_classifier/check_.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/effect_util/additionalEffect.h"
#ifdef OSL_SMP
#  include "osl/search/parallelSearch.h"
#  include "osl/misc/atomicCounter.h"
#  include "osl/misc/nonBlockDelete.h"
#endif
#include <stdexcept>
#include <iostream>
#include <iomanip>
#include <bitset>

#define search_assert(x, m) assert((x) || SearchState2::abort(m))

const int leaf_limit = 200;
const int split_min_limit = 0;
const int split_limit = 64;	// 0->1

const int max_splits_per_node = 5;

// 実験用
// splitするが同時に働くのは1 thread
// #define OSL_SMP_SPLIT1
// splitしない (逐次と同じ実行)
// #define OSL_SMP_NO_SPLIT
// #define OSL_SMP_NO_SPLIT_ROOT
// 内部ノードではsplitしない
// #define OSL_SMP_NO_SPLIT_INTERNAL
#ifdef OSL_SMP_NO_SPLIT
#  define OSL_SMP_NO_SPLIT_ROOT
#  define OSL_SMP_NO_SPLIT_INTERNAL
#endif

// debug
// #define REMEMBER_ALL_SHARED
// #define SEARCH_JOB_ID
// #define SHARED_ID
#if 1 // ndef NDEBUG
#  define SPLIT_STAT
#endif
// experimental
// #define DELAY_SPLIT

typedef osl::search::RealizationProbability Probabilities_t;

#ifdef OSL_SMP
static osl::AtomicCounter current_splits;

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

struct SplitFailed
{
};
#  ifdef SPLIT_STAT
static osl::AtomicCounter total_splits;
static osl::AtomicCounter cancelled_splits;
static osl::AtomicCounter parallel_abort;
#  endif

struct osl::search::AlphaBeta2Core::NodeProperty
{
  int priority;
  bool is_root;
  bool in_pv;
};

static osl::LightMutex cerr_mutex;

class osl::search::AlphaBeta2Core::Shared : boost::noncopyable
{
  friend class AlphaBeta2Core;
  friend class SearchJob<BLACK>;
  friend class SearchJob<WHITE>;
  AlphaBeta2Core searcher;
  // TODO direct nextMoves
  const MoveLogProbVector *moves;
  LightMutex next_move_mutex;
public:
  size_t index;
private:
  typedef std::list<std::pair<Worker*,boost::weak_ptr<JobContent> > > list_t;
  list_t splits;
  /** push したら増やす、popしたら減らす. lock はwating (Worker)のもの */
  int num_working;
public:
  Job eldest;
  int best_value;
  MoveLogProb best_move;
  Window window;
  size_t node_count;
  int alpha_update;
  int last_alpha_update;
  /** true if not all moves are examined */
  volatile bool stopped;
  volatile bool stopped_by_stopnow;
  /** mutex for variables all above */
  LightMutex mutex;
  const NodeProperty property;
  const int my_id;
  volatile bool try_more_split;
  Worker * volatile main_worker;
  volatile uint64_t siblings;

  Shared(const AlphaBeta2Core& s, Worker *wo,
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
  Shared(const AlphaBeta2Core& s, Worker *wo, int tried,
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
  ~Shared() 
  {
    shared_id.freeId(my_id);
#ifdef REMEMBER_ALL_SHARED
    LightMutex::scoped_lock lk(all_mutex);
    all_shared.erase(this);
#endif
  }
  bool validId() const { return my_id >= 0; }
  size_t moveSize() const { assert(moves); return moves->size(); }
  template <Player P>
  const std::pair<MoveLogProb,size_t> nextMove()
  {
    LightMutex::scoped_lock lk(next_move_mutex);
    const size_t old_index = index;
    if (property.is_root) {
      assert(moves);
      if (index < moves->size()) {
	++index;
	return std::make_pair((*moves)[old_index], old_index);
      }
      return std::make_pair(MoveLogProb(), old_index);
    }
    else {
      MoveLogProb m = searcher.nextMove<P>();
      if (m.validMove())
	++index;
      return std::make_pair(m, old_index);
    }
  }
  void doAnotherJob(SearchState2 *searcher, Worker *worker);
  void stopNowInLock()
  {
    stopped = true;
    stopped_by_stopnow = true;
    if (! eldest.isNull()) {
      eldest.stopNow();
      eldest = Job();
    }
  }
  void stopNowShared() 
  {
    LightMutex::scoped_lock lk(mutex);
    stopNowInLock();
  }
  template <Player P>
  const boost::shared_ptr<SearchJob<P> > makeSplit(Worker *, const boost::shared_ptr<Shared>&);
  template <Player P>
  void trySplit(Worker *, const boost::shared_ptr<Shared>&);
  void pop_back_all();
  size_t numSplits() 
  {
    LightMutex::scoped_lock lk(mutex);
    return splits.size();
  }

  void incNumWorking() 
  {
    boost::mutex::scoped_lock lk(main_worker->block_mutex);
    ++num_working;
  }
  void decNumWorking(int dec=1) 
  {
    boost::mutex::scoped_lock lk(main_worker->block_mutex);
    num_working -= dec;
    if (num_working == 0) {
      main_worker->block_condition.notify_one();
    }
  }
  int numWorking()
  {
    boost::mutex::scoped_lock lk(main_worker->block_mutex);
    return num_working;
  }

  static LightMutex all_mutex;
  static FixedCapacityVector<Shared*, 128> all_shared;
  static void report_all() 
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
  void dump()
  {
    std::cerr << " id " << my_id << " eld " 
	      << (eldest.getContent() ? eldest.getContent()->id() : -1)
	      << " ";
    if (eldest.getContent())
      eldest.getContent()->dump();
  }
  
  struct FreeEldest
  {
    boost::shared_ptr<AlphaBeta2Core::Shared>& target;
    FreeEldest(boost::shared_ptr<AlphaBeta2Core::Shared>& t) : target(t)
    {
    }
    ~FreeEldest()
    {
      LightMutex::scoped_lock lk(target->mutex);
      target->eldest = Job();
    }
  };
};

osl::LightMutex osl::search::AlphaBeta2Core::Shared::all_mutex;
osl::FixedCapacityVector<osl::search::AlphaBeta2Core::Shared*, 128> osl::search::AlphaBeta2Core::Shared::all_shared;

void osl::search::AlphaBeta2Core::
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
void osl::search::AlphaBeta2Core::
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

/* ------------------------------------------------------------------------- */

struct osl::search::AlphaBeta2Core::SearchJobData : boost::noncopyable
{
  AlphaBeta2Core searcher;		// copy
  // TODO delay copy by weak ptr
  typedef CheckmateSearcherHolder<checkmate_t> holder_t;
  boost::shared_ptr<Shared> shared;
  holder_t *checkmate_holder;
  size_t id;
  const bool is_root;
  SearchJobData(const AlphaBeta2Core& s,
		const boost::shared_ptr<Shared>& sh,
		int i)
    : searcher(s), shared(sh),
      checkmate_holder(s.checkmate_holder.get()), id(i), 
      is_root(sh->property.is_root)
  {
#ifdef SPLIT_STAT
    total_splits.inc();
#endif
  }
  virtual ~SearchJobData()
  {
  }
};

template <osl::Player Turn>
class osl::search::AlphaBeta2Core::SearchJob 
  : public JobContent, public SearchJobData
{
  int my_id;
public:
  static AtomicCounter counter;
  SearchJob(const AlphaBeta2Core& searcher,
	    const boost::shared_ptr<Shared>& shared,
	    int id)
    : JobContent(shared->property.priority, searcher.blocking), 
      SearchJobData(searcher, shared, id)
  {
#ifdef SEARCH_JOB_ID
    my_id = counter.valueAndinc();
#else
    my_id = 0;
#endif
    current_splits.inc();
  }
  ~SearchJob()
  {
    current_splits.dec();
  }
  int id() const { return my_id + playerToIndex(Turn)*200; }
  void operator()()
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
  size_t nodeCount() const { return this->searcher.nodeCount(); }
};

template <osl::Player Turn>
osl::AtomicCounter  osl::search::AlphaBeta2Core::SearchJob<Turn>::counter;

template <osl::Player P>
const boost::shared_ptr<osl::search::AlphaBeta2Core::SearchJob<P> > osl::search::AlphaBeta2Core::
Shared::makeSplit(Worker *worker, const boost::shared_ptr<Shared>& shared)
{
  LightMutex::scoped_lock lk(mutex);
  if (stopped)
    return boost::shared_ptr<osl::search::AlphaBeta2Core::SearchJob<P> >();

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

void osl::search::AlphaBeta2Core::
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
      const AlphaBeta2Core& s2 = dynamic_cast<SearchJobData*>(another_job.getContent())->searcher;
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

#endif

/* ------------------------------------------------------------------------- */
/*	Constructors							     */
/* ------------------------------------------------------------------------- */

osl::CArray<int, osl::search::AlphaBeta2Core::MaxDepth> osl::search::AlphaBeta2Core::depth_node_count;

osl::search::AlphaBeta2Core::
AlphaBeta2Core(const HashEffectState& s, checkmate_t& c, 
	       SimpleHashTable *t, CountRecorder& r)
  : SearchBase<eval::ProgressEval,SimpleHashTable,CountRecorder,RealizationProbability>(r, t), 
    SearchState2(s, c), AlphaBeta2Common(s), node_count(0)
{
#ifdef OSL_SMP
  checkmate_holder.reset(new CheckmateSearcherHolder<checkmate_t>
			 (checkmateSearcher()));
  setWorker(parallelSearch.getWorker());
#  ifndef NDEBUG
  parallelSearch.setVerbose(table->isVerbose());
#  endif
#endif
}

osl::search::AlphaBeta2Core::
AlphaBeta2Core(const AlphaBeta2Core& src, bool)
  : SearchBase<eval::ProgressEval,SimpleHashTable,CountRecorder,RealizationProbability>(src), 
    SearchState2(src), HasTimer(src), AlphaBeta2Common(src), 
    node_count(0)
{
  // copy outside of search
#ifdef OSL_SMP
  setWorkerInCopy(parallelSearch.getWorker());
  checkmate_holder.reset();
#endif
  assert(src.blocking == 0);
  for (size_t i=0; i<src.generators.size(); ++i) {
    generators.push_back(alloc());
    *generators[i] = *src.generators[i];
  }
}

osl::search::AlphaBeta2Core::
AlphaBeta2Core(const AlphaBeta2Core& src)
  : SearchBase<eval::ProgressEval,SimpleHashTable,CountRecorder,RealizationProbability>(src), 
    SearchState2(src), HasTimer(src), AlphaBeta2Common(src), 
    node_count(0)
{
  // clone in split
  if ((int)src.generators.size() > curDepth())
    makeGenerator() = *src.generators[curDepth()];
}

osl::search::AlphaBeta2Core::
~AlphaBeta2Core()
{
  for (size_t i=0; i<generators.size(); ++i)
    dealloc(generators[i]);
#ifdef OSL_SMP
  if (checkmate_holder.use_count() == 1)
    NonBlockDelete::reset(checkmate_holder);
#endif
}

osl::search::MoveGenerator *
osl::search::AlphaBeta2Core::alloc()
{
  return new MoveGenerator;
}

void osl::search::AlphaBeta2Core::dealloc(MoveGenerator *p)
{
  delete p;
}

osl::search::MoveGenerator& osl::search::AlphaBeta2Core::makeGenerator()
{
  const size_t cur_depth = curDepth();
  while (generators.size() <= cur_depth)
    generators.push_back(0);
  if (generators[cur_depth] == 0)
    generators[cur_depth] = alloc();
  return *generators[cur_depth];
}

/* ------------------------------------------------------------------------- */
/*	Methods for alpha beta search					     */
/* ------------------------------------------------------------------------- */

template <osl::Player P>
int osl::search::AlphaBeta2Core::
alphaBetaSearchAfterMove(const MoveLogProb& moved, Window w,
			 bool in_pv)
{
  assert(w.alpha(P) % 2);
  assert(w.beta(P) % 2);
  assert(alt(P) == state().getTurn());
  assert(P == moved.getMove().player());
  assert(eval::notLessThan(P, w.beta(P), w.alpha(P)));

  // Pが指した後でPの王に利きがある => 直前の手が非合法手
  if (EffectUtil::isKingInCheck(P, state())) {
    return this->minusInfty(P);
  }
  const Player Turn = PlayerTraits<P>::opponent;
  const size_t previous_node_count = nodeCount();
  int result;
  // 局面表が利用不可能の場合にこの関数と子孫で利用するrecord
  // TODO: class に max_depth だけ持たせるべき
  boost::scoped_ptr<SimpleHashRecord> record_if_unavailable;
  SimpleHashRecord *record 
    = table->allocate(currentHash(), curLimit());
  const bool has_table_record = record;
  if (! record) {
    record_if_unavailable.reset(new SimpleHashRecord());
    record = record_if_unavailable.get(); // memorize してはいけない
  }
  setCurrentRecord(record);
  record->is_king_in_check = EffectUtil::isKingInCheck(Turn, state());
#if 0
  // harmful now
  if (pass_count.loopByBothPass()) {
    return quiesce<Turn>(w);
  }
#endif
  ++node_count;
  int consumption = moved.getLogProb();
  if (record->is_king_in_check)
    consumption = std::min(150, consumption);
  
  // hash の手がない場合のiid
  if (in_pv 
      && (! record->bestMove().getMove().isNormal())) {
    for (int limit = curLimit(); limit > consumption+200;
	 limit -= 200) {
      searchAllMoves<Turn>(moved.getMove(), limit, 
			   record, w);
      if (! record->bestMove().validMove()) {
	Move quiesce_best = record->qrecord.bestMove();
	if (quiesce_best.isNormal())
	  record->setBestMove(SearchMove(MoveLogProb(quiesce_best, 100)));
      }
    }
  }
  if (! in_pv) {
    // null window search
    result = searchAllMoves<Turn>
      (moved.getMove(), consumption, record, 
       Window(w.alpha(P), w.alpha(P)));
  } else {
    // normal search
    result = searchAllMoves<Turn>(moved.getMove(), consumption, 
				  record, w);
  }
  bool extended = false;
  // extension if the alpha value is updated
  if (eval::betterThan(P, result, w.alpha(P))) {
    const bool is_pass = moved.getMove().isPass();
    if ((! in_pv && ! is_pass)
	|| (consumption > 100 && ! is_pass)
	|| (in_pv && is_pass)) {
      extended = true;
      if (consumption > 100)
	ext_limit.add(consumption - 100);
      result = searchAllMoves<Turn>(moved.getMove(), 100, record, w);
    }
  }
  ext.add(extended);

  if (has_table_record)
    record->addNodeCount(nodeCount() - previous_node_count);
  return result;
}

template <osl::Player Turn>
int osl::search::AlphaBeta2Core::
searchAllMoves(Move m, int limit_consumption, SimpleHashRecord *record, 
	       Window w)
{
  const Player P = PlayerTraits<Turn>::opponent;
  recorder.tryMove(MoveLogProb(m, limit_consumption),
		   w.alpha(P), curLimit());
  subLimit(limit_consumption);

  const int result = searchAllMoves<Turn>(record, w);

  addLimit(limit_consumption);
  recorder.recordValue(MoveLogProb(m, limit_consumption),
		       result,eval::betterThan(P, result, w.alpha(P)),
		       curLimit());
  return result;
}

template <osl::Player P>
void osl::search::AlphaBeta2Core::
testThreatmate(SimpleHashRecord *record, bool in_pv)
{
  if ((! record->is_king_in_check)
      && (! (record && record->threatmate().isThreatmate(P)))
      && tryThreatmate())
  {
    int threatmate_limit = 0;

    threatmate_limit = 4500-curDepth()*1000;
    threatmate_limit = std::max(threatmate_limit, 100);
    if (curLimit() >= table->minimumRecordLimit())
    {
      threatmate_limit = record->qrecord.threatmateNodesLeft(threatmate_limit);
    }
    else
    {
      threatmate_limit /= 2;		// for safety against multiple calls
    }

    if (! in_pv)
      threatmate_limit /= 2;
    if (root_limit < 800)
      threatmate_limit /= 2;

    Move threatmate_move;
    recorder.gotoCheckmateSearch(state(), threatmate_limit);
    bool threatmate
      = isThreatmateState<P>(threatmate_limit, threatmate_move, 
			     record->qrecord.threatmate_oracle);
    recorder.backFromCheckmateSearch();
    if (!threatmate && threatmate_limit == 0
	&& record->qrecord.threatmateNodesLeft(2)) {
      threatmate = isThreatmateStateShort<P>(2, threatmate_move);
    }
    if (threatmate)
    {
      record->threatmate().setThreatmate(P, threatmate_move);
    }
  }
}

template <osl::Player P>
bool osl::search::AlphaBeta2Core::
tryCheckmate(SimpleHashRecord *record, bool in_pv, Move& checkmate_move)
{
  int checkmate_limit = 1;
  if (! in_pv) {
    const SimpleHashRecord *parent = lastRecord(1);
    if (! (record->threatmate().mayHaveCheckmate(alt(P))
	   || (parent && parent->threatmate().maybeThreatmate(alt(P)))))
      return false;
    // simulation only
  }
  if (in_pv && root_limit >= 500) {
    int depth = curDepth();
    if (root_limit >= 700 && depth <= 3) {
      if (/*record_memorize &&*/ (depth <= 1))
	checkmate_limit = checkmate::limitToCheckCount(3500);
      else if (/* record_memorize &&*/ (depth == 2))
	checkmate_limit = 1000;
      else if (/* record_memorize &&*/ (depth == 3))
	checkmate_limit = 200;
    }
    else if (((root_limit - curLimit()) <= 500) || (depth <= 5))
    {
      assert(static_cast<unsigned int>(curLimit()) < 4096);
      checkmate_limit = checkmate::limitToCheckCount(std::max(0,curLimit()-200));
    }
    const SimpleHashRecord *parent = lastRecord(1);
    if (record->threatmate().mayHaveCheckmate(alt(P))
	|| (parent && parent->threatmate().maybeThreatmate(alt(P))))
      checkmate_limit += std::max(100, checkmate_limit);
    if (root_limit < 800)
      checkmate_limit /= 2;
  }
  if (curLimit() >= table->minimumRecordLimit())
  {
    // 詰将棋はある程度深さが増えたときだけ呼ぶ
    checkmate_limit = record->qrecord.checkmateNodesLeft(checkmate_limit);
    if (checkmate_limit <= 0)
      return false;
  }
  else
  {
    checkmate_limit /= 2;		// for safety against multiple calls
  }
  
  // 相手を詰ますことを考える 
  recorder.gotoCheckmateSearch(state(), checkmate_limit);
  const bool win = isWinningState<P>
    (checkmate_limit, checkmate_move, record->qrecord.attack_oracle);
  recorder.backFromCheckmateSearch();
  return win;
}

template <osl::Player P>
bool osl::search::AlphaBeta2Core::
tryCheckmateAgain(SimpleHashRecord *record, Move& checkmate_move,
		  int node_count, int best_value)
{
  int checkmate_limit = 1;
  if (EvalTraits<P>::betterThan(eval.captureValue(newPtypeO(P,KING)), best_value))
    checkmate_limit = node_count / 2; // この局面は必死 or 詰将棋以外のalt(P)の勝
  else 
    checkmate_limit = node_count / 8;

  checkmate_limit += 100;
  if (true /*record_memorize*/)
    checkmate_limit = record->qrecord.checkmateNodesLeft(checkmate_limit);
  recorder.gotoCheckmateSearch(state(), checkmate_limit);
  const bool win = isWinningState<P>
    (checkmate_limit, checkmate_move, record->qrecord.attack_oracle);
  recorder.backFromCheckmateSearch();

  return win;
}

bool osl::search::
AlphaBeta2Core::tryPass(SimpleHashRecord *record, Player P) const
{
  return ! record->is_king_in_check
    && ! record->threatmate().maybeThreatmate(P);
}

template <osl::Player P>
const osl::MoveLogProb osl::search::
AlphaBeta2Core::nextMove()
{
  MoveGenerator& generator = makeGenerator();
  SimpleHashRecord *record = lastRecord();
  switch (move_type[curDepth()]) {
  case HASH:
  {
    move_type[curDepth()] = TACTICAL; 
    const MoveLogProb best_move_in_table = record->bestMove().moveLogProb();
    generator.init(curLimit(), record, eval.progress32(), state(), 
		   best_move_in_table.getMove());
    if (best_move_in_table.validMove() && 
	validTableMove(state(), best_move_in_table, curLimit())) {
      return best_move_in_table;
    }
    if (curLimit() < leaf_limit) {
      move_type[curDepth()] = FINISH;
      break;
    }
  }
  // fall through
  // TODO: 打歩詰めはここでチェックすると早そう
  case TACTICAL:
  {
    MoveLogProb m = generator.nextTacticalMove<P>(*this);
    if (m.validMove())
      return m;
    // fall through
    move_type[curDepth()] = KILLER;
    killers[curDepth()].clear();
    if ((! record->is_king_in_check)
	&& ! record->threatmate().maybeThreatmate(P)
	&& (curLimit() >= 300)) {
      MoveVector killer_moves;	// TODO: 効率化
      getKillerMoves(killer_moves);
      for (MoveVector::const_iterator p=killer_moves.begin(); 
	   p!=killer_moves.end(); ++p) {
	assert(killers[curDepth()].size() < killers[curDepth()].capacity());
	killers[curDepth()].push_back(*p);
      }
      std::reverse(killers[curDepth()].begin(), killers[curDepth()].end());
    }
  }
  case KILLER:
  {
    killer_t& killers = this->killers[curDepth()];
    if (! killers.empty()) {
      Move m = killers[killers.size()-1];
      killers.pop_back();
      return MoveLogProb(m, 300);
    }
    // fall through
    move_type[curDepth()] = PASS;
  }
  case PASS:
    assert(record->is_king_in_check == EffectUtil::isKingInCheck(P, state()));
    move_type[curDepth()] = ALL;
    if (tryPass(record, P)) {
      const int pass_consumption = (curLimit() >= 600) ? 300 : 200;
      return MoveLogProb(Move::PASS(P), pass_consumption);
    }
    // TODO: pass の後の最善手
    // fall through
  case ALL:
  {
    MoveLogProb m = generator.nextMove<P>(*this);
    if (m.validMove())
      return m;
    move_type[curDepth()] = FINISH;
  }
  default:
    assert(move_type[curDepth()] == FINISH);
  }
  return MoveLogProb();
}
  

template <osl::Player P>
int osl::search::AlphaBeta2Core::
searchAllMoves(SimpleHashRecord *record, Window w)
{
#ifndef NDEBUG
  checkPointSearchAllMoves();
#endif
  assert(P == state().getTurn());
  search_assert(w.isConsistent(), lastMove());
  assert(curLimit() >= 0);

  assert(hasLastRecord(1));
  const SimpleHashRecord *parent = lastRecord(1);
  const int node_count_at_beginning = nodeCount();
  depth_node_count[curDepth()]++;

  move_type[curDepth()] = INITIAL;
  const bool in_pv = ! w.null();

  // テーブルにある値を調べる
  if (record) {
    if (in_pv) {
      if (record->hasLowerBound(SearchTable::CheckmateSpecialDepth)) {
	int lower_bound = record->lowerBound();
	if (isWinValue(P, lower_bound))
	  return lower_bound;
      }
    }
    else {			// ! in_pv
      int table_value = 0;
      if (record->hasGreaterLowerBound<P>(curLimit(), w.alpha(P), 
					  table_value)) {
	assert(eval::isConsistentValue(table_value));
	w.alpha(P) = table_value + EvalTraits<P>::delta;
	if (EvalTraits<P>::betterThan(table_value, w.beta(P))) {
	  recorder.tableHitLowerBound(P, table_value, w.beta(P), curLimit());
	  return table_value;
	}
      } 
      if (record->hasLesserUpperBound<P>(curLimit(), w.beta(P), table_value)) {
	assert(eval::isConsistentValue(table_value));
	w.beta(P) = table_value - EvalTraits<P>::delta;
	if (EvalTraits<P>::betterThan(w.alpha(P), table_value))
	{
	  recorder.tableHitUpperBound(P, table_value, w.alpha(P), curLimit());
	  return table_value;
	}
      }
    }

    Move checkmate_move=Move::INVALID();
    if ((!record->is_king_in_check)
	&& record->qrecord.checkmateNodesLeft(1)
	&& isWinningStateShort<P>(2, checkmate_move))
    {
      recordWinByCheckmate(P, record, checkmate_move);
      return winByCheckmate(P);
    }    
#ifndef DONT_USE_CHECKMATE
    assert(record);
    // try simulation or simple checkmate search
    int additional_limit = 0;		// simulation only
    if (parent && parent->threatmate().maybeThreatmate(alt(P)))
    {
      additional_limit = std::max(100, parent->qrecord.threatmateNodes()/8);
      additional_limit = record->qrecord.checkmateNodesLeft(additional_limit);
    }
    recorder.gotoCheckmateSearch(state(), additional_limit);
    const bool win = isWinningState<P>(additional_limit, checkmate_move, 
				       record->qrecord.attack_oracle);
    recorder.backFromCheckmateSearch();
    if (win) {      
      assert(checkmate_move.isValid());
      recordWinByCheckmate(P, record, checkmate_move);
      return winByCheckmate(P);
    }
#endif
  }
#ifdef OSL_SMP
  parallelSearch.checkStop();
#endif

  search_assert(w.isConsistent(), lastMove());
  const int initial_alpha = w.alpha(P);

#ifndef DONT_USE_CHECKMATE
  // 詰めろを考える
  testThreatmate<P>(record, in_pv);
#endif
  // 探索前に ThreatmateState を設定
  record->threatmate().update(P, (parent ? &(parent->threatmate()) : 0), 
			      EffectUtil::isKingInCheck(P, state()));

  MoveLogProb best_move;	// invalidated
  int best_value = minusInfty(P);
  int tried_moves = 0;
  int alpha_update = 0;
  int last_alpha_update = 0;

  // the first move
  MoveLogProb m = nextMove<P>();
  ++tried_moves;
  if (! m.validMove() || m.getLogProb() > curLimit()) {
    goto move_generation_failure;
  }
  int first_move_node;
  {
    const int previous_node_count = nodeCount();

    assert(eval::betterThan(P, w.alpha(P), best_value));
    const int result = alphaBetaSearch<P>(m, w, in_pv);
    if (eval::betterThan(P, result, best_value)) {
      best_value = result;
      best_move = m;
      if (eval::betterThan(P, best_value, w.alpha(P))) {
	w.alpha(P) = result + EvalTraits<P>::delta;;
	assert(best_move.validMove());
	++alpha_update;
	last_alpha_update = 1;
	if (eval::betterThan(P, result, w.beta(P))) {
	  mpn_cut.add(tried_moves);
	  if (move_type[curDepth()] >= ALL)
	    setKillerMove(best_move.getMove());
	  assert(best_move.validMove());
	  assert(! isWinValue(alt(P), best_value));
	  goto register_table;
	}
      }
    }
    first_move_node = nodeCount() - previous_node_count;
  }
  testTimeOut();

#ifndef DONT_USE_CHECKMATE
  if (in_pv)
  {
    Move checkmate_move;
    if (tryCheckmate<P>(record, in_pv, checkmate_move)) {
      assert(checkmate_move.isValid());
      best_value= winByCheckmate(P);
      recordWinByCheckmate(P, record, checkmate_move);
      return best_value;
    }
  }
#endif
  search_assert(w.isConsistent(), lastMove());
  if (curLimit() < leaf_limit)
    goto move_generation_failure;
  while (true) {
#if (defined OSL_SMP) && (! defined OSL_SMP_NO_SPLIT_INTERNAL)
    const bool prefer_split = curLimit() >= split_min_limit
      && (curLimit() >= 500 
	  // || (curLimit() >= 400 && curDepth() < 2)
	  || (first_move_node >= 100000));
    try {
      Worker *dummy;
      if (prefer_split
	  && parallelSearch.hasWaiting(blocking, dummy)) {
	if (examineMovesOther<P>(w, best_move, best_value, tried_moves,
				 alpha_update, last_alpha_update)) {
	  assert(best_move.validMove());
	  assert(best_move.getMove().player() == P);
	  if (move_type[curDepth()] >= ALL)
	    setKillerMove(best_move.getMove());
	  mpn_cut.add(tried_moves);    
	  goto register_table;
	}
	goto all_moves_done;
      }
    }
    catch(SplitFailed&) {
      // fall through
    }
#endif
    MoveLogProb m = nextMove<P>(); 
    if (! m.validMove())
      break;
    ++tried_moves;

    assert(eval::betterThan(P, w.alpha(P), best_value));
    const int result = alphaBetaSearch<P>(m, w, in_pv && ! best_move.validMove());
    if (eval::betterThan(P, result, best_value)) {
      best_value = result;
      best_move = m;
      if (eval::betterThan(P, best_value, w.alpha(P))) {
	w.alpha(P) = result + EvalTraits<P>::delta;;
	assert(best_move.validMove());
	++alpha_update;
	last_alpha_update = tried_moves;
	if (eval::betterThan(P, result, w.beta(P))) {
	  assert(best_move.validMove());
	  if (move_type[curDepth()] >= ALL)
	    setKillerMove(best_move.getMove());
	  mpn_cut.add(tried_moves);
	  goto register_table;
	}
      }
    }
  }
#if (defined OSL_SMP) && (! defined OSL_SMP_NO_SPLIT_INTERNAL)
all_moves_done:
#endif
  if (tried_moves == 1 && tryPass(record, P)) {
    // goto quiescence search if tried move is only null move
    goto move_generation_failure;
  }
  mpn.add(tried_moves);
  if (alpha_update) {
    this->alpha_update.add(alpha_update);
    this->last_alpha_update.add(last_alpha_update);
  }
register_table:
  assert(best_value == minusInfty(P) || best_move.validMove());
  assert(eval::isConsistentValue(best_value));

  if (record && record->threatmate().maybeThreatmate(P)) {
    // もう一度，相手を詰ますことを考える
#ifndef DONT_USE_CHECKMATE
    Move checkmate_move=Move::INVALID();
    if (tryCheckmateAgain<P>(record, checkmate_move, 
			     nodeCount() - node_count_at_beginning,
			     best_value)) {
      assert(checkmate_move.isValid());
      best_value= winByCheckmate(P);
      recordWinByCheckmate(P, record, checkmate_move);
      return best_value;
    }
  }
#endif
  if (isWinValue(alt(P), best_value))
  {
    // TODO: 直前の着手が(やけくそ)王手の連続だった場合
    // 必死ではなくて詰扱いの方が良い可能性はある
    best_value = brinkmatePenalty(P, curLimit()) + eval.value();

    // (この深さでは)上限==下限
    record->setAbsoluteValue(best_move, best_value, curLimit());
    return best_value;
  }
  else if (EvalTraits<P>::betterThan(w.alpha(P), initial_alpha)) {
    if (best_move.validMove()) {
      best_move.setLogProb(RealizationProbability::TableMove);
      assert(best_value % 2 == 0);
      record->setLowerBound(P, curLimit(), 
			    SearchMove(best_move), best_value);
    }
  }
  if (EvalTraits<P>::betterThan(w.beta(P), best_value)) {
    if (best_move.validMove()) {
      best_move.setLogProb(RealizationProbability::TableMove);
      record->setUpperBound(P, curLimit(), 
			    SearchMove(best_move), best_value);
    }
  }
  return best_value;
move_generation_failure:
  // 手を生成できなかった
  // limit が 200 未満だった場合と，以上だったが move generator が limit 以下の手を生成できなかった場合ここに来る
  best_value = quiesce<P>(w);
  if (record)
  {
    if (EvalTraits<P>::betterThan(best_value, initial_alpha)) {
      if (EvalTraits<P>::betterThan(w.beta(P), best_value)) {
	record->setAbsoluteValue(MoveLogProb(), best_value, curLimit());
      } else {
	recordLowerBound(P, record, curLimit(), SearchMove(), best_value);
      }
    }
    else 
    {
      assert(EvalTraits<P>::betterThan(w.beta(P), best_value));
      recordUpperBound(P, record, curLimit(), SearchMove(), best_value);
    }
  }
  assert(eval::isConsistentValue(best_value));
  return best_value;
}

#ifdef OSL_SMP
template <osl::Player P>
bool osl::search::
AlphaBeta2Core::testMoveOther(Shared& shared, const MoveLogProb& m, size_t index,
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
bool osl::search::AlphaBeta2Core::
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
void osl::search::AlphaBeta2Core::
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
#endif /* OSL_SMP */

template <osl::Player P>
int osl::search::AlphaBeta2Core::
quiesce(Window w)
{
  testTimeOut();
  
  typedef QuiescenceSearch2<eval::ProgressEval> qsearcher_t;
  qsearcher_t qs(*this, *table);
  Move last_move = lastMove();
  if (last_move.isInvalid())
    last_move = Move::PASS(alt(P));
  assert(w.alpha(P) % 2);
  assert(w.beta(P) % 2);

  bool probcut_suitable = w.null() || ! last_move.isNormal();
  if (! probcut_suitable) {
    const Position my_king = state().getKingPosition(P);
    probcut_suitable = (! Neighboring8Direct::hasEffect(state(), last_move.ptypeO(), 
							last_move.to(), my_king));
  }
  int result = probcut_suitable
    ? qs.template searchProbCut<P>(w.alpha(P), w.beta(P), eval, last_move)
    : qs.template search<P>(w.alpha(P), w.beta(P), eval, last_move, 8);

  node_count += qs.nodeCount();
  recorder.addQuiescenceCount(qs.nodeCount());
  assert(result % 2 == 0);
  return result;
}

template <osl::Player P>
int osl::search::AlphaBeta2Core::
quiesceExp(Window w)
{
  testTimeOut();

  // TODO: 静止探索の詰将棋
  // TODO: futility margin
  SimpleHashRecord *record = lastRecord();
  assert(record);
  Move best_move = record->qrecord.bestMove();
  const int qdepth = 2;
  const int previous_node_count = nodeCount();

  int result = // eval.value();
    quiesceRoot<P>(w, qdepth, best_move, record->threatmate());
  
  const size_t qnode = nodeCount() - previous_node_count;
  recorder.addQuiescenceCount(qnode);
  record->qrecord.setLowerBound(qdepth, result, best_move);
  return result;
}

template <osl::Player P>
struct osl::search::AlphaBeta2Core::NextQMove
{
  AlphaBeta2 *searcher;
  Window window;
  const int depth;
  int *result;
  DualThreatmateState threatmate;
  NextQMove(AlphaBeta2 *s, Window w, int d, int *r,
	    DualThreatmateState t)
    : searcher(s), window(w), depth(d), result(r), threatmate(t) {
  }
  void operator()(Position /*last_to*/) {
    *result = 
      searcher->quiesce<P>(window, depth, threatmate);
  }
};

template <osl::Player P>
bool osl::search::AlphaBeta2Core::
quiesceWithMove(Move move, Window w, int depth_left, Move& best_move, int& best_value, 
		const DualThreatmateState& threatmate)
{
  // TODO: futility margin
  int result;
  typedef NextQMove<PlayerTraits<P>::opponent> next_t;
  next_t helper(this, w, depth_left, &result, threatmate);

  const HashKey new_hash = currentHash().newHashWithMove(move);
  const eval_t old_eval = eval;
  ApplyMoveOfTurn::doMove(eval, state(), move);
  doUndoMoveOrPass<P,next_t>(new_hash, move, helper);
  eval = old_eval;

  if (eval::betterThan(P, result, best_value)) {
    best_value = result;
    best_move = move;
    if (eval::betterThan(P, best_value, w.alpha(P))) {
      w.alpha(P) = result + EvalTraits<P>::delta;;
      if (eval::betterThan(P, result, w.beta(P))) {
	return true;
      }
    }
  }
  return false;
}

template <osl::Player P>
int osl::search::AlphaBeta2Core::
quiesceRoot(Window w, int depth_left, Move& best_move, DualThreatmateState threatmate)
{
  assert(! EffectUtil::isKingInCheck(alt(P), state()));
  ++node_count;

  SimpleHashRecord& record = *lastRecord();
  assert(record.is_king_in_check == EffectUtil::isKingInCheck(P, state()));
  assert(depth_left > 0);

  int best_value = minusInfty(P);
  MoveGenerator& generator = makeGenerator();
  generator.init(200, &record, eval.progress32(), state(), 
		 best_move, true);
  int tried_moves = 0, tried_pass = 0;
  // previous 最善手を試す
  if (best_move.isNormal()) {
    ++tried_moves;
    if (quiesceWithMove<P>(best_move, w, depth_left-1, best_move, best_value,
			   threatmate))
      goto finish;
  }

  // fake stand pat
  if (! record.is_king_in_check 
      && ! threatmate.maybeThreatmate(P)
      && EvalTraits<P>::betterThan(eval.value(), w.alpha(P))) {
    ++tried_moves, ++tried_pass;
    if (quiesceWithMove<P>(Move::PASS(P), w, depth_left-1, best_move, best_value,
			   threatmate))
      goto finish;
  } else if (threatmate.maybeThreatmate(P)) {
    const int value = eval.value() + threatmatePenalty(P);
    best_value = EvalTraits<P>::max(best_value, value);
    if (EvalTraits<P>::betterThan(best_value, w.beta(P)))
      goto finish;
  }

  // captures or king escape
  for (MoveLogProb m = generator.nextTacticalMove<P>(*this); 
       m.validMove(); m = generator.nextTacticalMove<P>(*this)) {
    ++tried_moves;
    if (quiesceWithMove<P>(m.getMove(), w, depth_left-1, best_move, best_value,
			   threatmate))
      goto finish;
  } 

  // pawn drop foul?
  if (record.is_king_in_check) {
    if (tried_moves == 0) {
      if (lastMove().ptype() == PAWN && lastMove().isDrop())
	return winByFoul(P);
      return winByCheckmate(alt(P));
    }
    goto finish;
  }
  
  // pass
  if (! tried_pass) {
    if (quiesceWithMove<P>(Move::PASS(P), w, depth_left-1, best_move, best_value,
			   threatmate))
      goto finish;
  }
finish:
  return best_value;
}

template <osl::Player P>
int osl::search::AlphaBeta2Core::
quiesce(Window w, int depth_left, DualThreatmateState parent_threatmate)
{
  if (EffectUtil::isKingInCheck(alt(P), state())) {
    return this->minusInfty(alt(P));
  }

  ++node_count;

  SimpleHashRecord record;
  record.is_king_in_check = EffectUtil::isKingInCheck(P, state());

  DualThreatmateState threatmate;
  threatmate.update(P, &parent_threatmate, record.is_king_in_check);

  int best_value = minusInfty(P);
  if (threatmate.maybeThreatmate(P)) {
    best_value = eval.value() + threatmatePenalty(P);
    if (EvalTraits<P>::betterThan(best_value, w.beta(P)))
      return best_value;
  }

  // TODO: 玉の回りのtakeback延長
  if (depth_left <= 0) {
    if (record.is_king_in_check) {
      if (lastMove().capturePtype() != PTYPE_EMPTY)
	depth_left +=2;
      else
	depth_left = 0;
    }
    else if (threatmate.maybeThreatmate(P)) {
      if (threatmate.mayHaveCheckmate(alt(P))) {
	Move checkmate_move;
	bool win = isWinningState<P>(10, checkmate_move, record.qrecord.attack_oracle);
	if (win)
	  return winByCheckmate(P);
      }
      return best_value;
    }
    else {
      if (threatmate.mayHaveCheckmate(alt(P))
	  || ImmediateCheckmate::hasCheckmateMove<P>(state()))
	return eval.value() + threatmatePenalty(alt(P));
      if (ImmediateCheckmate::hasCheckmateMove<PlayerTraits<P>::opponent>(state()))
	return eval.value() + threatmatePenalty(P);
      return eval.value();
    }
  }

  if (! record.is_king_in_check) {
    if (ImmediateCheckmate::hasCheckmateMove<P>(state())) {
      return winByCheckmate(P);
    }
  }
  MoveGenerator& generator = makeGenerator();
  generator.init(200, &record, eval.progress32(), state(), 
		 Move(), true);
  int tried_moves = 0, tried_pass = 0;
  Move best_move;
  // fake stand pat
  if (! record.is_king_in_check 
      && ! threatmate.maybeThreatmate(P)
      && EvalTraits<P>::betterThan(eval.value(), w.alpha(P))) {
    ++tried_moves, ++tried_pass;
    if (quiesceWithMove<P>(Move::PASS(P), w, depth_left-1, best_move, best_value,
			   threatmate))
      goto finish;
  } 

  // captures or king escape
  for (MoveLogProb m = generator.nextTacticalMove<P>(*this); 
       m.validMove(); m = generator.nextTacticalMove<P>(*this)) {
    ++tried_moves;
    if (quiesceWithMove<P>(m.getMove(), w, depth_left-1, best_move, best_value,
			   threatmate))
      goto finish;
  } 

  // pawn drop foul?
  if (record.is_king_in_check) {
    if (tried_moves == 0) {
      if (lastMove().ptype() == PAWN && lastMove().isDrop()) 
	return winByFoul(P);
      return winByCheckmate(alt(P));
    }
    goto finish;
  }
  
  // pass
  if (! tried_pass) {
    if (quiesceWithMove<P>(Move::PASS(P), w, depth_left-1, best_move, best_value,
			   threatmate))
      goto finish;
  }
finish:
  return best_value;
}

void osl::search::AlphaBeta2Core::updateCheckmateCount()
{
#ifdef OSL_SMP
  recorder.setCheckmateCount(checkmate_holder->totalNodeCount());
#else
  recorder.setCheckmateCount
    (checkmateSearcher().totalNodeCount());
#endif
}

void osl::search::AlphaBeta2Core::
showPV(std::ostream& os, int result, Move m) const
{
#ifdef OSL_SMP
  LightMutex::scoped_lock lk(cerr_mutex);
#endif
  os << "  " << std::setfill(' ') << std::setw(6) << result << " ";
  showPV(os, m);
}

void osl::search::AlphaBeta2Core::
showPV(std::ostream& os, Move m) const
{
  assert(m.isNormal()); // do not pass at root
  MoveVector moves;
  size_t quiesce_start = (size_t)-1;
  moves.push_back(m);
  HashKey key = currentHash().newHashWithMove(m);
  table->getPV(key, moves, &quiesce_start);

  for (size_t i=0; i<moves.size(); ++i) {
    if (i == quiesce_start)
      os << "| ";
    os << record::csa::show(moves[i]) << " ";
  }
  os << std::endl;
}

#ifdef OSL_SMP
template <osl::Player P>
void osl::search::
AlphaBeta2Core::testMoveRoot(Shared& shared, const MoveLogProb& m)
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
void osl::search::AlphaBeta2Core::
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
void osl::search::AlphaBeta2Core::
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
#endif

template <osl::Player P>
void osl::search::AlphaBeta2Core::
examineMovesRoot(const MoveLogProbVector& moves, size_t i, Window window,
		 MoveLogProb& best_move, int& best_value)
{
  for (;i<moves.size(); ++i) {
    testTimeOut();
    const MoveLogProb& m = moves[i];
    const int result = alphaBetaSearch<P>(m, window, false);
    if (eval::betterThan(P, result, best_value)) {
      window.alpha(P) = result + EvalTraits<P>::delta;
      best_move = moves[i];
      best_value = result;
      if (table->isVerbose()) {
	showPV(std::cerr, result, m.getMove());
      }
      if (eval::betterThan(P, result, window.beta(P))) {
	assert(! isWinValue(alt(P), result));
	break;
      }
    }
  }
}

template <osl::Player P>
struct osl::search::AlphaBeta2Core::NextMove
{
  AlphaBeta2Core *searcher;
  const MoveLogProb& moved;
  Window window;
  int *result;
  bool in_pv;
  NextMove(AlphaBeta2Core *s, const MoveLogProb& md, Window w, int *r,
	   bool p)
    : searcher(s), moved(md), window(w), result(r), in_pv(p) {
    assert(P == md.getMove().player());
  }
  void operator()(Position /*last_to*/) {
#ifndef NDEBUG
    const int cur_limit = searcher->curLimit();
#endif
    *result = 
      searcher->alphaBetaSearchAfterMove<P>(moved, window, in_pv);
    assert(cur_limit == searcher->curLimit() || searcher->SearchState2Core::abort());
  }
};

template <osl::Player P>
int osl::search::AlphaBeta2Core::
alphaBetaSearch(const MoveLogProb& search_move, Window w, bool in_pv)
{
  assert(w.alpha(P) % 2);
  assert(w.beta(P) % 2);
  const Move move = search_move.getMove();
  assert(P == move.player());
  assert(P == state().getTurn());
  assert(eval::notLessThan(P, w.beta(P), w.alpha(P)));

  if ((! timerAvailable()) && (! timer.isInvalid()) && (! timer.timeLeft()))
    throw misc::NoMoreTime();
#ifdef OSL_SMP
  parallelSearch.checkStop();
#endif
  // TODO: more efficient way to find foul
  if (! move.isPass()
      && (move_classifier::MoveAdaptor<move_classifier::PawnDropCheckmate<P> >
	  ::isMember(state(), move))) {
    return winByFoul(alt(P));
  }

  const HashKey new_hash = currentHash().newHashWithMove(move);
  assert(P == move.player());

  if (move.isPass())
    pass_count.inc(P);

  // 千日手確認
  if (! pass_count.loopByBothPass()) {
    const Sennichite next_sennichite
      = repetition_counter.isAlmostSennichite(new_hash);
    if (next_sennichite.isDraw())
      return drawValue();
    if (next_sennichite.hasWinner())
      return winByFoul(next_sennichite.winner());
    assert(next_sennichite.isNormal());
  }

  if (! move.isPass()) {
    // 優越関係確認
    const DominanceCheck::Result has_dominance
      = DominanceCheck::detect(repetition_counter.history(), new_hash);
    if (has_dominance == DominanceCheck::LOSE)
      return winByLoop(alt(P));
    if (has_dominance == DominanceCheck::WIN)
      return winByLoop(P);
    // 連続王手駒捨て
    if (move.capturePtype() == PTYPE_EMPTY) {
      const int sacrifice_count = countSacrificeCheck2(curDepth());
      if (sacrifice_count == 2) {
	// 3回目は指さない
	const Position to = move.to();
	int offence = state().countEffect(P, to) + (move.isDrop() ? 1 : 0);
	const int deffense = state().hasEffectBy(alt(P), to); // max1
	if (offence <= deffense)
	  offence += AdditionalEffect::count2(state(), to, P);
	if (offence <= deffense) {
	  return winByLoop(alt(P));
	}
      }
    }
  }

  // 探索
  int result;
  NextMove<P> helper(this, search_move, w, &result, in_pv);

  recorder.addNodeCount();  
  const eval_t old_eval = eval;
  ApplyMoveOfTurn::doMove(eval, state(), move);
  doUndoMoveOrPass<P,NextMove<P> >
    (new_hash, move, helper);
  eval = old_eval;

  if (move.isPass())
    pass_count.dec(P);

  while ((int)generators.size() > curDepth()+2) {
    dealloc(generators[generators.size()-1]);
    generators.pop_back();
  }
    
  return result;
}

/* ------------------------------------------------------------------------- */

osl::search::AlphaBeta2::
AlphaBeta2(const HashEffectState& s, checkmate_t& c, 
	   SimpleHashTable *t, CountRecorder& r)
  : AlphaBeta2Core(s, c, t, r)
{
}

osl::search::AlphaBeta2::
AlphaBeta2(const AlphaBeta2& src)
  : AlphaBeta2Core(src, true)
{
  // copy outside of search
}

osl::search::AlphaBeta2::
~AlphaBeta2()
{
}

osl::Move osl::search::AlphaBeta2::
computeBestMoveIteratively(int limit, const int step, 
			   const int initial_limit, int node_limit,
			   const misc::RealTime& initial_stop_shedule)
{
  setStopSchedule(initial_stop_shedule);

  const bool use_signal_timer = hasSchedule();
  if (use_signal_timer)
  {
    this->timer = stopSchedule();
    setTimeOut(timer.getTimeLeftInSeconds());
  }
  else
  {
    this->timer = misc::RealTime(6000);
  }

  recorder.resetNodeCount();

  double last_iteration_consumed = 0;
  double total_consumed = 0;
  int limit_iterative = initial_limit;
  Move last_best_move = Move::INVALID();

#ifdef OSL_SMP
  assert(shared_id.shared_available);
#  ifdef SPLIT_STAT
  total_splits.setValue(0);
  cancelled_splits.setValue(0);
  parallel_abort.setValue(0);
#  endif
  if (current_splits.value())
    std::cerr << "info: alive split " << current_splits.value() << "\a\n";
  // assert(current_splits.value() == 0);
#endif
  if (table->isVerbose()) {
    std::cerr << state() << "eval " << eval.value()
	      << " progress " << eval.progress32().value() << "\n";
  }

  clock_t last_clock = clock();
  try
  {
    MoveLogProb search_move;
    alphaBetaSearchRoot(search_move, 0);
    if (table->isVerbose())
      std::cerr << "=> quiesce "
		<< record::csa::show(search_move.getMove()) << "\n";
    while (limit_iterative < limit)
    {
      this->timer = stopSchedule();
      if (table->isVerbose())
	std::cerr << "=> iteration " << limit_iterative 
		  << " " << timer.getTimeLeftInDouble() << " left ("
		  << last_iteration_consumed << ", " << total_consumed << ")"  << "\n";
      recorder.startSearch(limit_iterative);
      const int previous_node_count = nodeCount();
      alphaBetaSearchRoot(search_move, limit_iterative);

      last_best_move = search_move.getMove();
      last_iteration_consumed = timer.getConsumedInDouble() - total_consumed;
      total_consumed += last_iteration_consumed;

      updateCheckmateCount();
      if (table->isVerbose()) {
	std::cerr << "selected " 
		  << record::csa::show(search_move.getMove());
	std::cerr << "  mpn " << mpn.getAverage() 
		  << " cut " << mpn_cut.getAverage()
		  << " alpha " << alpha_update.getAverage()
		  << " last " << last_alpha_update.getAverage()
		  << " ext " << ext.getAverage()
		  << " ext_limit " << ext_limit.getAverage();
	clock_t clock_next = clock();
#ifdef OSL_SMP
	std::cerr << " cpu " << 100.0*(clock_next - last_clock)/CLOCKS_PER_SEC / last_iteration_consumed;
#  ifdef SPLIT_STAT
	std::cerr << " splits " << total_splits.value() << " cancel " << cancelled_splits.value()
		  << " abort " << parallel_abort.value();
#  endif
#endif
	std::cerr << "\n";
	last_clock = clock_next;
      }
      bool time_over = false;
      if (hasSchedule()) {
	const double current_time_left = stopSchedule().getTimeLeftInDouble();
	if (current_time_left 
	    < last_iteration_consumed * next_iteration_coefficient)
	  time_over = true;
	if (! time_over) {
	  SimpleHashRecord *record
	    = table->find(currentHash());
	  if (record) {
	    record->addNodeCount(nodeCount() - previous_node_count);
	  }
	}
      }
      time_over = time_over || (recorder.nodeCount() *8 > node_limit)
	|| recorder.checkmateCount() > CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT;
      recorder.finishSearch(search_move.getMove(), 
			    total_consumed,
			    /*time_over &&*/ table->isVerbose());
      testTimeOut();
      if (time_over) {
	if (table->isVerbose())
	  std::cerr << "iteration stop at " << limit_iterative << "\n";
	goto finish;
      }
      limit_iterative += step;
    }
    if (table->isVerbose())
      std::cerr << "=> final iteration " << limit_iterative 
		<< " " << timer.getTimeLeftInDouble() << " left ("
		<< last_iteration_consumed << ", " << total_consumed << ")"  << "\n";
    while (true) {
      recorder.startSearch(limit);
      try {
	alphaBetaSearchRoot(search_move, limit);
      } catch (...) {
	updateCheckmateCount();
	last_iteration_consumed = timer.getConsumedInDouble() - total_consumed;
	total_consumed += last_iteration_consumed;
	recorder.finishSearch(search_move.getMove(), total_consumed,
			      table->isVerbose());
	throw;
      }
      last_iteration_consumed = timer.getConsumedInDouble() - total_consumed;
      total_consumed += last_iteration_consumed;
      updateCheckmateCount();
      recorder.finishSearch(search_move.getMove(), total_consumed,
			    table->isVerbose());
      last_best_move = search_move.getMove();

      if (last_best_move.isNormal())
	break;
      testTimeOut();

      // ほっておくと投了
      if (limit >= 2000)
	break;

      limit += 200;
      if (table->isVerbose())
	std::cerr << "  extend limit to " << limit << " before resign\n";
      last_clock = clock();
    }
  }
  catch (std::exception& e)
  {
    std::cerr << "std exception " << e.what() << "\n";
  }
  catch (...)
  {
    std::cerr << "unknown exception\n";
#ifndef NDEBUG
    throw;
#endif
  }
finish:
  if (use_signal_timer)
    resetTimeOut();
  if (table->isVerbose()) {
    std::cerr << "selected " << record::csa::show(last_best_move);
    std::cerr << "  mpn " << mpn.getAverage()
	      << " cut " << mpn_cut.getAverage()
	      << " alpha " << alpha_update.getAverage()
	      << " last " << last_alpha_update.getAverage()
	      << " ext " << ext.getAverage()
	      << " ext_limit " << ext_limit.getAverage();
#ifdef OSL_SMP
    clock_t clock_used = clock() - last_clock;
    std::cerr << " cpu " << 100.0*clock_used/CLOCKS_PER_SEC / last_iteration_consumed;
#  ifdef SPLIT_STAT
    std::cerr << " splits " << total_splits.value() << " cancel " << cancelled_splits.value() 
	      << " abort " << parallel_abort.value();
#  endif
#endif
    std::cerr << "\n";
  }
  return last_best_move;
}

template <osl::Player P>
int osl::search::AlphaBeta2::
alphaBetaSearchRoot(Window window, MoveLogProb& best_move, int limit)
{
  assert(P == state().getTurn());
  assert(window.alpha(P) % 2);
  assert(window.beta(P) % 2);
  setRoot(limit);
  assert(curDepth() == 0);
#ifdef OSL_SMP
  assert(shared_id.shared_available);
  assert(Shared::all_shared.empty());
#endif

  // まずテーブルを牽く
  SimpleHashRecord *record_in_table
    = table->allocate(currentHash(), limit);
  SimpleHashRecord *record = record_in_table;
  boost::scoped_ptr<SimpleHashRecord> record_if_not_allocated;
  if (! record)
  {
    record_if_not_allocated.reset(new SimpleHashRecord());
    record = record_if_not_allocated.get();
  }
  assert(record);
  setRootRecord(record);
  assert(rootRecord() == record);
  assert(hasLastRecord() && lastRecord() == record);

  if (record_in_table) {
    int table_value = 0;
    const MoveLogProb m = record_in_table->bestMove().moveLogProb();
    if (! m.getMove().isNormal())
      record_in_table->resetValue();
    else if (record->hasGreaterLowerBound<P>(curLimit(), window.beta(P), 
					     table_value)) {
      best_move = m;
      return table_value;
    }
  }

  // gather all moves
  MoveLogProbVector moves;
  MoveGenerator& generator = makeGenerator();
  const MoveLogProb last_best_move = record->bestMove().moveLogProb();
  {
    MoveLogProbVector raw_moves;
    record->is_king_in_check = EffectUtil::isKingInCheck(P, state());
    generator.init(curLimit(), record, eval.progress32(), state(), last_best_move.getMove());
    if (last_best_move.getMove().isNormal())
      raw_moves.push_back(last_best_move);
    generator.generateAll<P>(*this, raw_moves);

    // clean up losing moves
    for (size_t i=0; i<raw_moves.size(); ++i) {
      const HashKey key = currentHash().newHashWithMove(raw_moves[i].getMove());
      const SimpleHashRecord *record = table->find(key);
      if (record) {
	if (record->hasLowerBound(SearchTable::CheckmateSpecialDepth)
	    && isWinValue(alt(P), record->lowerBound()))
	  continue;
      }
      moves.push_back(raw_moves[i]);
    }
  }

  if (moves.size() == 1) {
    best_move = moves[0];
    return (window.alpha(P)+window.beta(P))/2;	// XXX
  }

  if (limit == 0) {
    int result = quiesce<P>(fullWindow(P));
    best_move = MoveLogProb(record->qrecord.bestMove(), 100);
    return result;
  }
  
#ifndef DONT_USE_CHECKMATE
  // 詰将棋を呼んでみる root では沢山呼んでも問題ない
  const int check_limit 
    = ((limit < 500) 
       ? 800 
       : ((limit < 700) ? 3800 : 4000));
  const int checkmate_max = std::max((size_t)50000,
				     checkmate::limitToCheckCount(check_limit));
  const int checkmate_node = record->qrecord.checkmateNodesLeft(checkmate_max);
  if (checkmate_node > 0)
  {
    const bool my_king_in_check
      = state().hasEffectBy(alt(P),state().getKingPosition(P));
    if (my_king_in_check)
    {
      // 相手から王手がかかっている
      recorder.gotoCheckmateSearch(state(), checkmate_node);
      const bool lose = isLosingState<P>(checkmate_node/4);
      recorder.backFromCheckmateSearch();
      if (lose)
      {
	best_move = MoveLogProb(Move::INVALID(),100);
	recordLoseByCheckmate(P, record);
	return winByCheckmate(alt(P));
      }
    }
    // 詰まされなければ，相手を詰ますことを考える 
    {
      Move checkmate_move;
      recorder.gotoCheckmateSearch(state(), checkmate_node);
      const bool win = isWinningState<P>
	(checkmate_node, checkmate_move, record->qrecord.attack_oracle);
      recorder.backFromCheckmateSearch();
      if (win)
      {
	best_move = MoveLogProb(checkmate_move,100);
	recordWinByCheckmate(P, record, checkmate_move);
	return winByCheckmate(P);
      }
    }
    // 詰めろを考える
    if ((! my_king_in_check)
	&& (! (record->threatmate().isThreatmate(P))))
    {
      Move threatmate_move;
      recorder.gotoCheckmateSearch(state(), checkmate_node);
      const bool threatmate 
	= isThreatmateState<P>
	(checkmate_node, threatmate_move, record->qrecord.threatmate_oracle);
      recorder.backFromCheckmateSearch();
      if (threatmate)
      {
	if (record)
	  record->threatmate().setThreatmate(P, threatmate_move);
	if (table->isVerbose())
	  std::cerr << "  root threatmate " << threatmate_move << "\n";
      }
    }

  }
#endif

#if OSL_SMP
  parallelSearch.setMasterAlarm(alarmSwitch());
#endif
  const int ValueNone = window.alpha(P) - EvalTraits<P>::delta;
  int best_value = ValueNone;
  try {
    // first move
    size_t i=0;
    for (;i<moves.size() && best_value == ValueNone; ++i) {
      const MoveLogProb& m = moves[i];
      const int result = alphaBetaSearch<P>(m, window, true);
      if (eval::betterThan(P, result, best_value)) {
	window.alpha(P) = result + EvalTraits<P>::delta;
	best_move = m;
	best_value = result;
	if (table->isVerbose()) {
	  showPV(std::cerr, result, m.getMove());
	}
	if (eval::betterThan(P, result, window.beta(P))) {
	  assert(! isWinValue(alt(P), result));
	}
      }
    }
    if (! eval::betterThan(P, window.alpha(P), window.beta(P))) {
      // others
#if (defined OSL_SMP) && (! defined OSL_SMP_NO_SPLIT_ROOT)
      examineMovesRootPar<P>(moves, i, window, best_move, best_value);
#else
      examineMovesRoot<P>(moves, i, window, best_move, best_value);
#endif
    }
  } catch (misc::NoMoreTime&) {
    if (best_move.validMove()
	&& best_move.getMove() != last_best_move.getMove()) {
      if (table->isVerbose())
	std::cerr << "! use better move than the last best move\n";
    }
    else {
#ifdef OSL_SMP
      parallelSearch.waitAll();
#endif      
      throw;
    }
  }
  
  assert(best_value % 2 == 0);
  record->setLowerBound(P, curLimit(), SearchMove(best_move),
			best_value);
#ifdef OSL_SMP
  parallelSearch.waitAll();
#endif      
  return best_value;
}


void osl::search::AlphaBeta2::setRoot(int limit)
{
  SearchState2::setRoot(limit);
  SimpleHashRecord *record = table->allocate(currentHash(), limit);
  assert(record);
  setRootRecord(record);  
  move_type[curDepth()] = INITIAL;
}

void osl::search::AlphaBeta2::makeMove(Move move)
{
  assert(state().isValidMove(move));
  ApplyMoveOfTurn::doMove(eval, state(), move);
  SearchState2::makeMove(move);

  SimpleHashRecord *record 
    = table->allocate(currentHash(), curLimit());
  assert(record);
  move_type[curDepth()] = INITIAL;
  record->is_king_in_check = EffectUtil::isKingInCheck(state().getTurn(), state());
  setCurrentRecord(record);
}

bool osl::search::AlphaBeta2::
isReasonableMove(Move /*move*/, int /*pawn_sacrifice*/)
{
  return true;
}


void osl::search::AlphaBeta2::
showNodeDepth(std::ostream& os)
{
  int max_depth=0;
  for (int i=MaxDepth-1; i>=0; --i) {
    if (depth_node_count[i] || depth_node_count_quiesce[i]) {
      max_depth = i;
      break;
    }
  }
  int max_count=0;
  for (int i=0; i<max_depth; ++i) {
    max_count = std::max(max_count, 
			 depth_node_count[i]+depth_node_count_quiesce[i]);
  }

  int unit = std::max(max_count/79, 100);
  for (int i=0; i<max_depth; ++i) {
    os << std::setw(3) << i << " " 
       << std::string(depth_node_count[i]/unit, '*')
       << std::string(depth_node_count_quiesce[i]/unit, '+')
       << std::endl;
  }
}

void osl::search::AlphaBeta2::
clearNodeDepth()
{
  depth_node_count.fill(0);
  depth_node_count_quiesce.fill(0);  
}
/* ------------------------------------------------------------------------- */

#endif /* _ALPHABETA_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
