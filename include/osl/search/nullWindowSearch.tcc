#ifndef _NULLWINDOW_SEARCH_TCC
#define _NULLWINDOW_SEARCH_TCC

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
  rootDepth = history.size();
  rootLimit = limit;
  assert(curDepth() == 0);
  curLimit = limit;
  int maxVal = minusInfty(P);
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
	  assert(curLimit == searcher->getCurLimit() ||
		 (std::cout << searcher->state << std::endl <<
		  moved.getMove() << std::endl,0)
	    );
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
  assert(P == state.getTurn());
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
  assert(alt(P) == state.getTurn());
  assert(P == getPlayer(moved.getMove()));
  assert(betterThan(P, nullWindow.alpha(), baseVal));

  const Player Turn = PlayerTraits<P>::opponent;
  typedef null_window::NullWindowSearchPolicy<NullWindowSearch,Turn,false>
    normal_policy_t;
  typedef null_window::NullWindowSearchPolicy<NullWindowSearch,Turn,true>
    extend_policy_t;
  MoveLogProb bestMove;

  
  // normal search
  recorder.tryMove(moved,nullWindow.alpha(),curLimit);
  curLimit -= moved.getLogProb();
  assert(0 <= curLimit);

  normal_policy_t normalPolicy(this, getNullWindow());
  int val = framework_t::template searchAllMoves<Turn,normal_policy_t>
    (normalPolicy, bestMove);

  curLimit += moved.getLogProb();
  recorder.recordValue(moved,val,betterThan(P, val,baseVal),
		       curLimit);

  if (! betterThan(P, val, baseVal))
    return val;
  if ((! bestMoveExtension) && (! betterThan(P, val, nullWindow.alpha())))
    return val;

  // first extension
  if (moved.getLogProb() > Probabilities::reSearch + reSearchLimitMargin) 
  {
    // 初めから深い読みだった時は延長しない。

    recorder.retryMove(moved,nullWindow.alpha(),curLimit,1);
    curLimit -= Probabilities::reSearch;
    assert(0 <= curLimit);

    val = framework_t::template searchAllMoves<Turn,normal_policy_t>
      (normalPolicy, bestMove);

    curLimit += Probabilities::reSearch;
    recorder.recordValue(moved,val,betterThan(P, val,baseVal),
			 curLimit);
  }
  
  if (bestMoveExtension)
    return val;
  if (! betterThan(P, val, nullWindow.alpha()))
    return val;

  // second extension
#ifndef NO_BEST_MOVE_EXTENSION
  // 再々探索 相手の最善手はカットがおこらなくても延長するモードに入る
  extend_policy_t extendPolicy(this, getNullWindow());

  recorder.retryMove(moved,nullWindow.alpha(),curLimit,2);
  curLimit -= Probabilities::reSearch;

  val = framework_t::template searchAllMoves<Turn,extend_policy_t>
    (extendPolicy, bestMove);

  curLimit += Probabilities::reSearch;
  recorder.recordValue(moved, val, betterThan(P, val,baseVal),
		       curLimit);
#endif
  return val;
}

/* ------------------------------------------------------------------------- */

#endif /* _NULLWINDOW_SEARCH_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
