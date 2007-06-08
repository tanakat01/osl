/* alphaBeta2Parallel.h
 */
#ifndef _ALPHABETA2PARALLEL_H
#define _ALPHABETA2PARALLEL_H

#ifdef OSL_SMP

#include "osl/search/alphaBeta2.h"
#include "osl/search/parallelSearch.h"
#include "osl/misc/atomicCounter.h"
#include "osl/misc/nonBlockDelete.h"
#include <boost/shared_ptr.hpp>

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

namespace osl
{
  namespace search
  {
    struct SplitFailed
    {
    };

    extern AtomicCounter parallel_abort;
    extern AtomicCounter total_splits;
    extern AtomicCounter cancelled_splits;
    extern AtomicCounter current_splits;

    const int split_min_limit = 0;
    const int split_limit = 64;	// 0->1

    const int max_splits_per_node = 5;
  }
}

struct osl::search::AlphaBeta2Tree::NodeProperty
{
  int priority;
  bool is_root;
  bool in_pv;
};

class osl::search::AlphaBeta2Tree::Shared : boost::noncopyable
{
  friend class AlphaBeta2Tree;
  friend class SearchJob<BLACK>;
  friend class SearchJob<WHITE>;
  AlphaBeta2Tree searcher;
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

  Shared(const AlphaBeta2Tree& s, Worker *wo,
	 const MoveLogProbVector& m, size_t start,
	 int v, MoveLogProb b, Window w, 
	 const NodeProperty& p); // root
  Shared(const AlphaBeta2Tree& s, Worker *wo, int tried,
	 int v, MoveLogProb b, Window w, const NodeProperty& p); // not root
  ~Shared();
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
  static void report_all();
  void dump();
  struct FreeEldest
  {
    boost::shared_ptr<AlphaBeta2Tree::Shared>& target;
    FreeEldest(boost::shared_ptr<AlphaBeta2Tree::Shared>& t) : target(t)
    {
    }
    ~FreeEldest()
    {
      LightMutex::scoped_lock lk(target->mutex);
      target->eldest = Job();
    }
  };
};

struct osl::search::AlphaBeta2Tree::SearchJobData : boost::noncopyable
{
  AlphaBeta2Tree searcher;		// copy
  // TODO delay copy by weak ptr
  typedef CheckmateSearcherHolder<checkmate_t> holder_t;
  boost::shared_ptr<Shared> shared;
  holder_t *checkmate_holder;
  size_t id;
  const bool is_root;
  SearchJobData(const AlphaBeta2Tree& s,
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
class osl::search::AlphaBeta2Tree::SearchJob 
  : public JobContent, public SearchJobData
{
  int my_id;
public:
  static AtomicCounter counter;
  SearchJob(const AlphaBeta2Tree& searcher,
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
  void operator()();
  size_t nodeCount() const { return this->searcher.nodeCount(); }
};

#endif /* OSL_SMP */

#endif /* _ALPHABETA2PARALLEL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
