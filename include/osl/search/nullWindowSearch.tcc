#ifndef _NULLWINDOW_SEARCH_TCC
#define _NULLWINDOW_SEARCH_TCC

#include "osl/search/nullWindowSearch.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/search/searchFramework.tcc"

/** 再々探索をさせたくないときに定義する */
// #define NO_BEST_MOVE_EXTENSION

/* ------------------------------------------------------------------------- */
/*	Constructors							     */
/* ------------------------------------------------------------------------- */

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::NullWindowSearch<State,MoveGenerator,Table,Recorder,Probabilities>::
NullWindowSearch(const State& s, typename framework_t::checkmate_t& c, 
		 MoveStack& h, Table *t, const Recorder& r)
  : framework_t(s, c, h, t, r), null_window(0)
{
}
  
template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::NullWindowSearch<State,MoveGenerator,Table,Recorder,Probabilities>::
~NullWindowSearch()
{
}

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
int osl::search::NullWindowSearch<State,MoveGenerator,Table,Recorder,Probabilities>::
nullWindowSearch(int threshold, const MoveLogProb& move, int limit)
{
  assert(threshold % 2);
  assert(! framework_t::isWinValue(BLACK, threshold));
  assert(! framework_t::isWinValue(WHITE, threshold));

  null_window = NullWindow(threshold);
  framework_t::rootDepth = framework_t::history.size();
  framework_t::rootLimit = limit;
  assert(framework_t::curDepth() == 0);
  framework_t::curLimit = limit;
  int maxVal = framework_t::minusInfty(P);
  MoveLogProb bestMove;
  nullWindowSearch<P,false>(move, maxVal, bestMove);
  return maxVal;
}

namespace osl
{
  namespace search
  {
    namespace null_window
    {
      /**
       * examineMoves 経由で実行するコード
       */
      template <typename NullWindowSearch, Player P,
		bool bestMoveExtension>
      struct NullWindowSearchPolicy
      {
	NullWindowSearch *searcher;
	NullWindow my_window;
	NullWindowSearchPolicy(NullWindowSearch *s, NullWindow window) 
	  : searcher(s), my_window(window)
	{
	}
	/** @return cut できるか */
	bool searchWithMove(const MoveLogProb& ml, int& maxVal, 
			    MoveLogProb& bestMove) const
	{
	  return (*searcher).template
	    nullWindowSearch<P,bestMoveExtension>
	    (ml, maxVal, bestMove);
	}
	static const bool isBestMoveExtension = bestMoveExtension;
	const NullWindow window() const { return my_window; }
	template <class Recorder>
	bool isOutOfWindow(Player p, const SimpleHashRecord& record, 
			   int limit, int& val, const Recorder& recorder) const
	{
	  assert(P == p);
	  return NullWindowUtil<P,NullWindowSearch,bestMoveExtension>::
	    isOutOfWindow(record, limit, my_window, val, recorder);
	}
	void recordToTable(Player p,
			   SimpleHashRecord *record, int limit, 
			   const MoveLogProb& bestMove, int val) const
	{
	  assert(P == p);
	  assert(record);
	  if (EvalTraits<P>::betterThan(val, my_window.alpha()))
	  {
	    searcher->recordLowerBound(P, record, limit, bestMove, val);
	  }
	  else
	  {
	    assert(EvalTraits<P>::betterThan(my_window.alpha(), val));
	    searcher->recordUpperBound(P, record, limit, bestMove, val);
	  }
	}
      };

      /**
       * searchWithMove から呼ばれる
       * @param P move を指す手番
       */
      template <typename NullWindowSearch, Player P, bool bestMoveExtension>
      struct DoUndoNullWindow
      {
	NullWindowSearch *searcher;
	const MoveLogProb& moved;
	int *maxVal;
	DoUndoNullWindow(NullWindowSearch *s, const MoveLogProb& md, int *m)
	  : searcher(s), moved(md), maxVal(m)
	{
	  assert(P == md.getMove().player());
	}
	void operator()(Position /*last_to*/)
	{
#ifndef NDEBUG
	  const int curLimit = searcher->getCurLimit();
#endif
	  *maxVal = (*searcher).template 
	    nullWindowSearchAfterMove<P,bestMoveExtension>
	    (moved, *maxVal);
	  assert(curLimit == searcher->getCurLimit());
	}
      };
    } // namespace search
  } // namespace null_window
} // namespace osl

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P, bool bestMoveExtension>
bool osl::search::NullWindowSearch<State,MoveGenerator,Table,Recorder,Probabilities>::
nullWindowSearch(const MoveLogProb& move, int& max_val, MoveLogProb& best_move)
{
  assert(P == move.getMove().player());
  assert(P == framework_t::state.getTurn());
  assert(eval::betterThan(P, null_window.beta(), max_val));
    
  typedef null_window::DoUndoNullWindow<NullWindowSearch,P,bestMoveExtension> 
    helper_t;
  int val = max_val;
  helper_t helper(this, move, &val);
  framework_t::template searchWithMove<P,helper_t>(move, helper);
  if (eval::betterThan(P, val, max_val))
  {
    max_val = val;
    best_move = move;
    if (eval::betterThan(P, val, null_window.alpha()))
      return true;
  }
  return false;
}

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P> inline
int osl::search::NullWindowSearch<State,MoveGenerator,Table,Recorder,Probabilities>::
normalSearch(const MoveLogProb& moved, int logprob, int baseVal, MoveLogProb& bestMove)
{
  const Player Turn = PlayerTraits<P>::opponent;
  typedef null_window::NullWindowSearchPolicy<NullWindowSearch,Turn,false>
    normal_policy_t;

  framework_t::recorder.tryMove(moved,
				null_window.alpha(),framework_t::curLimit);
  framework_t::curLimit -= logprob;
  assert(0 <= framework_t::curLimit);

  normal_policy_t normalPolicy(this, nullWindow());
  const int val = framework_t::template searchAllMoves<Turn,normal_policy_t>
    (normalPolicy, bestMove);

  framework_t::curLimit += logprob;
  framework_t::recorder.recordValue(moved,val,eval::betterThan(P, val,baseVal),
				    framework_t::curLimit);
  return val;
}

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P, bool bestMoveExtension>
int osl::search::NullWindowSearch<State,MoveGenerator,Table,Recorder,Probabilities>::
nullWindowSearchAfterMove(const MoveLogProb& moved, int baseVal)
{
  assert(alt(P) == framework_t::state.getTurn());
  assert(P == moved.getMove().player());
  assert(eval::betterThan(P, null_window.alpha(), baseVal));

  const Player Turn = PlayerTraits<P>::opponent;
  typedef null_window::NullWindowSearchPolicy<NullWindowSearch,Turn,true>
    extend_policy_t;
  MoveLogProb bestMove;

  // normal search
  int val = normalSearch<P>(moved, moved.getLogProb(), baseVal, bestMove);

  if (! eval::betterThan(P, val, baseVal))
    return val;
  if ((! bestMoveExtension) 
      && (! eval::betterThan(P, val, null_window.alpha())))
    return val;

  // first extension
  // 多重反復深化
  if (moved.getLogProb() 
      > Probabilities::reSearch*4 + framework_t::reSearchLimitMargin) 
  {
    val = normalSearch<P>(moved, Probabilities::reSearch*4, baseVal, bestMove);
    if (! eval::betterThan(P, val, baseVal))
      return val;
    if ((! bestMoveExtension)
	&& (! eval::betterThan(P, val, null_window.alpha())))
      return val;
  }
  if (moved.getLogProb() 
      > Probabilities::reSearch*2 + framework_t::reSearchLimitMargin) 
  {
    val = normalSearch<P>(moved, Probabilities::reSearch*2, baseVal, bestMove);
    if (! eval::betterThan(P, val, baseVal))
      return val;
    if ((! bestMoveExtension) 
	&& (! eval::betterThan(P, val, null_window.alpha())))
      return val;
  }
  if (moved.getLogProb() 
      > Probabilities::reSearch + framework_t::reSearchLimitMargin) 
  {
    val = normalSearch<P>(moved, Probabilities::reSearch, baseVal, bestMove);
  }
  
  if (bestMoveExtension)
    return val;
  if (! eval::betterThan(P, val, null_window.alpha()))
    return val;

  // second extension
#ifndef NO_BEST_MOVE_EXTENSION
  // 再々探索 相手の最善手はカットがおこらなくても延長するモードに入る
  if (Probabilities::defaultProb != Probabilities::reSearch)
  {
    extend_policy_t extendPolicy(this, nullWindow());

    framework_t::recorder.retryMove(moved, null_window.alpha(),
				    framework_t::curLimit,2);
    framework_t::curLimit -= Probabilities::reSearch;

    val = framework_t::template searchAllMoves<Turn,extend_policy_t>
      (extendPolicy, bestMove);

    framework_t::curLimit += Probabilities::reSearch;
    framework_t::recorder.recordValue(moved, val, 
				      eval::betterThan(P, val,baseVal),
				      framework_t::curLimit);
  }
#endif
  return val;
}

/* ------------------------------------------------------------------------- */

#endif /* _NULLWINDOW_SEARCH_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
