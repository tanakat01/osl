#include "osl/search/alphaBeta.h"
#include "osl/search/nullWindowSearch.tcc"
#include "osl/search/simpleHashRecord.h"

#ifndef _ALPHABETA_TCC
#define _ALPHABETA_TCC

/** 再々探索をさせたくないときに定義する */
// #define NO_BEST_MOVE_EXTENSION


/* ------------------------------------------------------------------------- */
/*	Constructors							     */
/* ------------------------------------------------------------------------- */

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::AlphaBeta<State,MoveGenerator,Table,Recorder,Probabilities>::
AlphaBeta(const State& s, typename framework_t::checkmate_t& c, MoveStack& h,
	  Table *t, const Recorder& r)
  : base_t(s, c, h, t, r)
{
}
  
template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::AlphaBeta<State,MoveGenerator,Table,Recorder,Probabilities>::
~AlphaBeta()
{
}

/* ------------------------------------------------------------------------- */
/*	Methods for alpha beta search					     */
/* ------------------------------------------------------------------------- */

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::Move osl::search::AlphaBeta<State,MoveGenerator,Table,Recorder,Probabilities>::
computeBestMoveIteratively(int limit, const int step, 
			   const int initialLimit, int nodeLimit)
{
  recorder.resetNodeCount();
  int limitIterative = initialLimit;
  MoveLogProb bestMove;
  while (limitIterative < limit)
  {
    recorder.startSearch(limitIterative);
    const int bestValue = alphaBetaSearch(bestMove, limitIterative);
    recorder.finishSearch(bestMove, bestValue);
#ifndef DONT_USE_CHECKMATE
    recorder.checkMateStatus(checkmateSearcher.black().getTotalNodeCount());
    recorder.checkMateStatus(checkmateSearcher.white().getTotalNodeCount());
#endif
    if (recorder.currentNodeCount() *8 > nodeLimit)
    {
      std::cerr << "iteration stop\n";
      return bestMove.getMove();
    }
    limitIterative += step;
  }
  std::cerr << "go to final iteration\n";
  recorder.startSearch(limitIterative);
  const int bestValue = alphaBetaSearch(bestMove, limitIterative);
  recorder.finishSearch(bestMove, bestValue);
  return bestMove.getMove();
}

namespace osl
{
  namespace search
  {
    namespace alpha_beta
    {
      /**
       * examineMoves 経由で実行するコード
       * (alpha beta window search の場合)
       */
      template <typename AlphaBeta, Player P>
      struct AlphaBetaSearchPolicy
      {
	AlphaBeta *searcher;
	mutable AlphaBetaWindow abWindow;	
	AlphaBetaSearchPolicy(AlphaBeta *s, AlphaBetaWindow w) 
	  : searcher(s), abWindow(w) 
	{
	}
	/** @return cut できるか */
	bool searchWithMove(const MoveLogProb& ml, int& maxVal, 
			    MoveLogProb& bestMove) const
	{
	  return (*searcher).template
	    alphaBetaSearch<P>(ml, abWindow, maxVal, bestMove);
	}
	static const bool isBestMoveExtension = false;
	AlphaBetaWindow& window() const { return abWindow; }
	template <class Recorder>
	bool isOutOfWindow(Player p, const SimpleHashRecord& record, 
			   int limit, int& val, const Recorder& recorder) const
	{
	  assert(P == p);
	  return AlphaBetaWindowUtil<P,AlphaBeta>::
	    isOutOfWindow(record, limit, abWindow, val, recorder);
	}
	void recordToTable(Player p, SimpleHashRecord *record, int limit, 
			   const MoveLogProb& bestMove, int val) const
	{
	  assert(P == p);
	  assert(record);
	  if (EvalTraits<P>::betterThan(abWindow.beta(), val))
	  {
	    searcher->recordUpperBound(P, record, limit, bestMove, val);
	  }
	  if (EvalTraits<P>::betterThan(abWindow.alpha(), val))
	  {
	    searcher->recordLowerBound(P, record, limit, bestMove, val);
	  }
	}
      };

      /**
       * searchWithMove から呼ばれる
       * @param P move を指す(指した)手番
       */
      template <typename AlphaBeta, Player P>
      struct DoUndoAlphaBeta
      {
	AlphaBeta *searcher;
	const MoveLogProb& moved;
	AlphaBetaWindow window;
	int *result;
	DoUndoAlphaBeta(AlphaBeta *s, const MoveLogProb& md, AlphaBetaWindow w,
			int *r)
	  : searcher(s), moved(md), window(w), result(r)
	{
	  assert(P == getPlayer(md.getMove()));
	}
	void operator()(Position /*lastTo*/)
	{
#ifndef NDEBUG
	  const int curLimit = searcher->getCurLimit();
#endif
	  MoveLogProb bestMove;
	  *result = (*searcher).template 
	    alphaBetaSearchAfterMove<P>(moved, window, bestMove);
	  assert(curLimit == searcher->getCurLimit());
	}
      };
    } // namespace search
  } // namespace alpha_beta
} // namespace osl

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
int osl::search::AlphaBeta<State,MoveGenerator,Table,Recorder,Probabilities>::
alphaBetaSearch(AlphaBetaWindow window, MoveLogProb& bestMove, int limit)
{
  assert(window.alpha() % 2 == 0);
  assert(window.beta() % 2 == 0);
  rootDepth = history.size()-1;
 	// nullWindowSearch と詰将棋の深さを揃えるための細工
  rootLimit = limit;
  assert(curDepth() == 1);
  curLimit = limit;

  // まずテーブルを牽く
  SimpleHashRecord *record = table->find(state.getHash());
  if (record)
  {
    int tableVal;
    if (AlphaBetaWindowUtil<P,base_t>::isOutOfWindow(*record, limit, 
						     window, tableVal))
    {
      bestMove = record->bestMove;
      return tableVal;
    }
  }
#ifndef DONT_USE_CHECKMATE
  // 詰将棋を呼んでみる root では沢山呼んでも問題ない
  if (record)
  {
    const int rootCheckMateMax = checkmate::limitToCheckCount(3800);
    int rootCheckMateLimit = rootCheckMateMax - record->checkMateNodes;
    if (rootCheckMateLimit >= 0)
    {
      PathEncoding path(state.getTurn(), history.size()); // TODO: path 管理
      record->checkMateNodes = rootCheckMateMax;
      if(state.hasEffectBy(alt(P),state.template getKingPosition<P>()))
      {
	// 相手から王手がかかっている
	recorder.gotoCheckMateSearch(state, rootCheckMateLimit);
	const bool lose = checkmateSearcher.template isLosingState<P>
	  (rootCheckMateLimit, state, path, history.lastMove());
	recorder.backFromCheckMateSearch();
	if (lose)
	{
	  bestMove = MoveLogProb(MOVE_INVALID,100);
	  recordLoseByCheckMate(P, record);
	  return winValue(alt(P));
	}
      }
      // 詰まされなければ，相手を詰ますことを考える 
      {
	Move checkMateMove;
	recorder.gotoCheckMateSearch(state, rootCheckMateLimit);
	const bool win = checkmateSearcher.
	  template isWinningState<P>
	  (rootCheckMateLimit, state, path, checkMateMove);
	recorder.backFromCheckMateSearch();
	if (win)
	{
	  bestMove = MoveLogProb(checkMateMove,100);
	  recordWinByCheckMate(P, record, checkMateMove);
	  return winValue(P);
	}
      }
    }
  }
#endif

  typedef alpha_beta::AlphaBetaSearchPolicy<AlphaBeta,P>
    ab_policy_t;
  ab_policy_t abPolicy(this, window);
  return framework_t::template searchAllMoves<P,ab_policy_t>(abPolicy, bestMove);
}

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
bool osl::search::AlphaBeta<State,MoveGenerator,Table,Recorder,Probabilities>::
alphaBetaSearch(const MoveLogProb& move, 
		AlphaBetaWindow& w, int& baseVal, MoveLogProb& bestMove)
{
  // 引数のbaseVal は，low fail の場合でもそれらしい最善手を求めるために必要
  assert(w.alpha() % 2 == 0);
  assert(w.beta() % 2 == 0);
  assert(P == getPlayer(move.getMove()));
  assert(P == state.getTurn());
  // std::cerr << P << " " << w.beta() << " " << w.alpha() << "\n";
  assert(betterThan(P, w.beta(), w.alpha()));
  assert(! betterThan(P, baseVal, w.alpha()));

  typedef alpha_beta::DoUndoAlphaBeta<AlphaBeta,P> helper_t;
  int val;
  helper_t helper(this, move, w, &val);
  framework_t::template searchWithMove<P,helper_t>(move, helper);
  if (betterThan(P, val, baseVal))
  {
    baseVal = val;
    bestMove = move;
    if (betterThan(P, val, w.alpha()))
    {
      w.alpha() = val;
      if (notLessThan(P, val, w.beta()))
	return true;
    }
  }
  return false;
}

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
int osl::search::AlphaBeta<State,MoveGenerator,Table,Recorder,Probabilities>::
alphaBetaSearchAfterMove(const MoveLogProb& moved, AlphaBetaWindow w,
			 MoveLogProb& bestMove)
{
  assert(w.alpha() % 2 == 0);
  assert(w.beta() % 2 == 0);
  assert(alt(P) == state.getTurn());
  assert((! moved.validMove()) || (P == getPlayer(moved.getMove())));
  assert(betterThan(P, w.beta(), w.alpha()));

  const Player Turn = PlayerTraits<P>::opponent;
  typedef null_window::NullWindowSearchPolicy<AlphaBeta,Turn,false>
    null_policy_t;
  typedef alpha_beta::AlphaBetaSearchPolicy<AlphaBeta,Turn>
    ab_policy_t;

  nullWindow.alpha() = w.alpha() + delta(P);
  assert(nullWindow.alpha() % 2);
  // null window search
  recorder.tryMove(moved, nullWindow.alpha(), curLimit);
  curLimit -= moved.getLogProb();
  assert(0 <= curLimit);

  null_policy_t nullPolicy(this, getNullWindow());
  int val = framework_t::template searchAllMoves<Turn,null_policy_t>(nullPolicy, bestMove);

  curLimit += moved.getLogProb();
  recorder.recordValue(moved,val,betterThan(P, val, w.alpha()),
		       curLimit);

  if (! betterThan(P, val, w.alpha()))
    return val;

  // 最善手を更新したら再探索
  recorder.retryMove(moved, w.alpha(), curLimit, 1);
  curLimit -= Probabilities::reSearch;
  assert(0 <= curLimit);

  ab_policy_t abPolicy(this, w.flipPlayer());
  val = framework_t::template searchAllMoves<Turn,ab_policy_t>(abPolicy, bestMove);

  curLimit += Probabilities::reSearch;
  recorder.recordValue(moved,val,betterThan(P, val, w.alpha()),
		       curLimit);
  
  return val;
}

/* ------------------------------------------------------------------------- */

#endif /* _ALPHABETA_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
