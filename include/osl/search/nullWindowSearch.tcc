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
  : framework_t(s, c, h, t, r), nullWindow(0)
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
  nullWindow = NullWindow(threshold);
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
	NullWindow nullWindow;
	NullWindowSearchPolicy(NullWindowSearch *s, NullWindow window) 
	  : searcher(s), nullWindow(window)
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
	NullWindow window() const { return nullWindow; }
	template <class Recorder>
	bool isOutOfWindow(Player p, const SimpleHashRecord& record, 
			   int limit, int& val, const Recorder& recorder) const
	{
	  assert(P == p);
	  return NullWindowUtil<P,NullWindowSearch,bestMoveExtension>::
	    isOutOfWindow(record, limit, nullWindow, val, recorder);
	}
	void recordToTable(Player p,
			   SimpleHashRecord *record, int limit, 
			   const MoveLogProb& bestMove, int val) const
	{
	  assert(P == p);
	  assert(record);
	  if (EvalTraits<P>::betterThan(val, nullWindow.alpha()))
	  {
	    searcher->recordLowerBound(P, record, limit, bestMove, val);
	  }
	  else
	  {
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
	  assert(P == getPlayer(md.getMove()));
	}
	void operator()(Position /*lastTo*/)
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
nullWindowSearch(const MoveLogProb& move, int& maxVal, MoveLogProb& bestMove)
{
  assert(P == getPlayer(move.getMove()));
  assert(P == framework_t::state.getTurn());
  assert(betterThan(P, nullWindow.beta(), maxVal));
    
  typedef null_window::DoUndoNullWindow<NullWindowSearch,P,bestMoveExtension> 
    helper_t;
  int val = maxVal;
  helper_t helper(this, move, &val);
  framework_t::template searchWithMove<P,helper_t>(move, helper);
  if (betterThan(P, val, maxVal))
  {
    maxVal = val;
    bestMove = move;
    if (betterThan(P, val, nullWindow.alpha()))
      return true;
  }
  return false;
}

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P, bool bestMoveExtension>
int osl::search::NullWindowSearch<State,MoveGenerator,Table,Recorder,Probabilities>::
nullWindowSearchAfterMove(const MoveLogProb& moved, int baseVal)
{
  assert(alt(P) == framework_t::state.getTurn());
  assert(P == getPlayer(moved.getMove()));
  assert(betterThan(P, nullWindow.alpha(), baseVal));

  const Player Turn = PlayerTraits<P>::opponent;
  typedef null_window::NullWindowSearchPolicy<NullWindowSearch,Turn,false>
    normal_policy_t;
  typedef null_window::NullWindowSearchPolicy<NullWindowSearch,Turn,true>
    extend_policy_t;
  MoveLogProb bestMove;

  
  // normal search
  framework_t::recorder.tryMove(moved,nullWindow.alpha(),framework_t::curLimit);
  framework_t::curLimit -= moved.getLogProb();
  assert(0 <= framework_t::curLimit);

  normal_policy_t normalPolicy(this, getNullWindow());
  int val = framework_t::template searchAllMoves<Turn,normal_policy_t>
    (normalPolicy, bestMove);

  framework_t::curLimit += moved.getLogProb();
  framework_t::recorder.recordValue(moved,val,betterThan(P, val,baseVal),
				    framework_t::curLimit);

  if (! betterThan(P, val, baseVal))
    return val;
  if ((! bestMoveExtension) && (! betterThan(P, val, nullWindow.alpha())))
    return val;

  // first extension
#if 0
  // 多重反復深化
  if (moved.getLogProb() > 400 + framework_t::reSearchLimitMargin) 
  {
    // 初めから深い読みだった時は延長しない。

    framework_t::recorder.retryMove(moved,nullWindow.alpha(),framework_t::curLimit,1);
    framework_t::curLimit -= Probabilities::reSearch;
    assert(0 <= framework_t::curLimit);

    val = framework_t::template searchAllMoves<Turn,normal_policy_t>
      (normalPolicy, bestMove);

    framework_t::curLimit += Probabilities::reSearch;
    framework_t::recorder.recordValue(moved,val,betterThan(P, val,baseVal),
				      framework_t::curLimit);
#if 0
    if (! betterThan(P, val, nullWindow.alpha()))
      return val;
#endif
  }
  if (moved.getLogProb() > 200 + framework_t::reSearchLimitMargin) 
  {
    // 初めから深い読みだった時は延長しない。

    framework_t::recorder.retryMove(moved,nullWindow.alpha(),framework_t::curLimit,1);
    framework_t::curLimit -= Probabilities::reSearch;
    assert(0 <= framework_t::curLimit);

    val = framework_t::template searchAllMoves<Turn,normal_policy_t>
      (normalPolicy, bestMove);

    framework_t::curLimit += Probabilities::reSearch;
    framework_t::recorder.recordValue(moved,val,betterThan(P, val,baseVal),
				      framework_t::curLimit);
#if 0
    if (! betterThan(P, val, nullWindow.alpha()))
      return val;
#endif
  }
#endif
  if (moved.getLogProb() > Probabilities::reSearch + framework_t::reSearchLimitMargin) 
  {
    // 初めから深い読みだった時は延長しない。

    framework_t::recorder.retryMove(moved,nullWindow.alpha(),framework_t::curLimit,1);
    framework_t::curLimit -= Probabilities::reSearch;
    assert(0 <= framework_t::curLimit);

    val = framework_t::template searchAllMoves<Turn,normal_policy_t>
      (normalPolicy, bestMove);

    framework_t::curLimit += Probabilities::reSearch;
    framework_t::recorder.recordValue(moved,val,betterThan(P, val,baseVal),
				      framework_t::curLimit);
  }
  
  if (bestMoveExtension)
    return val;
  if (! betterThan(P, val, nullWindow.alpha()))
    return val;

  // second extension
#ifndef NO_BEST_MOVE_EXTENSION
  // 再々探索 相手の最善手はカットがおこらなくても延長するモードに入る
  if (Probabilities::defaultProb != Probabilities::reSearch)
  {
    extend_policy_t extendPolicy(this, getNullWindow());

    framework_t::recorder.retryMove(moved,nullWindow.alpha(),framework_t::curLimit,2);
    framework_t::curLimit -= Probabilities::reSearch;

    val = framework_t::template searchAllMoves<Turn,extend_policy_t>
      (extendPolicy, bestMove);

    framework_t::curLimit += Probabilities::reSearch;
    framework_t::recorder.recordValue(moved, val, betterThan(P, val,baseVal),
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
