#include "osl/search/alphaBeta.h"
#include "osl/search/nullWindowSearch.tcc"
#include "osl/search/simpleHashRecord.h"
#include <iostream>

#ifndef _ALPHABETA_TCC
#define _ALPHABETA_TCC

/** 再々探索をさせたくないときに定義する */
// #define NO_BEST_MOVE_EXTENSION


/* ------------------------------------------------------------------------- */
/*	Constructors							     */
/* ------------------------------------------------------------------------- */

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::AlphaBeta<Eval,MoveGenerator,Table,Recorder,Probabilities>::
AlphaBeta(const HashEffectState& s, typename framework_t::checkmate_t& c, 
	  Table *t, const Recorder& r)
  : base_t(s, c, history, t, r), timer(60)
{
}
  
template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::AlphaBeta<Eval,MoveGenerator,Table,Recorder,Probabilities>::
~AlphaBeta()
{
}

/* ------------------------------------------------------------------------- */
/*	Methods for alpha beta search					     */
/* ------------------------------------------------------------------------- */

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::Move osl::search::AlphaBeta<Eval,MoveGenerator,Table,Recorder,Probabilities>::
computeBestMoveIteratively(int limit, const int step, 
			   const int initial_limit, int node_limit,
			   const misc::RealTime& timer)
{
  this->timer = timer;
  base_t::recorder.resetNodeCount();
  int limit_iterative = initial_limit;
  Move last_best_move = Move::PASS();

  try
  {
    MoveLogProb search_move;
    while (limit_iterative < limit)
    {
      if (base_t::table->isVerbose())
	std::cerr << "iteration " << limit_iterative 
		  << " " << timer.getTimeLeftApprox() << " left\n";
      base_t::recorder.startSearch(limit_iterative);
      const int best_value = alphaBetaSearch(search_move, limit_iterative);
      base_t::recorder.finishSearch(search_move, best_value, base_t::table->isVerbose());

      if (base_t::table->isVerbose())
	std::cerr << "selected " 
		  << record::csa::show(search_move.getMove()) << "\n";
#ifndef DONT_USE_CHECKMATE
      base_t::recorder.checkmateStatus(base_t::checkmateSearcher.searcher(BLACK).getTotalNodeCount());
      base_t::recorder.checkmateStatus(base_t::checkmateSearcher.searcher(WHITE).getTotalNodeCount());
#endif
      if (base_t::recorder.currentNodeCount() *8 > node_limit)
      {
	if (base_t::table->isVerbose())
	  std::cerr << "iteration stop\n";
	return search_move.getMove();
      }
      limit_iterative += step;
      last_best_move = search_move.getMove();
    }
    if (base_t::table->isVerbose())
      std::cerr << "go to final iteration\n";
    base_t::recorder.startSearch(limit_iterative);
    const int best_value = alphaBetaSearch(search_move, limit_iterative);
    base_t::recorder.finishSearch(search_move, best_value, base_t::table->isVerbose());
    last_best_move = search_move.getMove();
  }
  catch (std::exception& e)
  {
    std::cerr << "std exception " << e.what() << "\n";
  }
  catch (...)
  {
    std::cerr << "unkown exception\n";
  }
  if (base_t::table->isVerbose())
    std::cerr << "selected " << record::csa::show(last_best_move) << "\n";
  return last_best_move;
}

namespace osl
{
  namespace search
  {
    /** AlphaBeta に関係するサブクラス */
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
	bool searchWithMove(const SearchMove& ml, int& maxVal, 
			    SearchMove& bestMove) const
	{
	  return (*searcher).template
	    alphaBetaSearch<P>(ml, abWindow, maxVal, bestMove);
	}
	static const bool isBestMoveExtension = false;
	AlphaBetaWindow& window() const { return abWindow; }
	template <class Recorder>
	TableHit isOutOfWindow(Player p, const SimpleHashRecord& record, 
			   int limit, int& val, const Recorder& recorder) const
	{
	  assert(P == p);
	  return AlphaBetaWindowUtil<P,AlphaBeta>::
	    isOutOfWindow(record, limit, abWindow, val, recorder);
	}
	void recordToTable(Player p, SimpleHashRecord *record, int limit, 
			   const SearchMove& bestMove, int val) const
	{
	  assert(P == p);
	  assert(record);
	  assert(limit >= 0);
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
	const SearchMove& moved;
	AlphaBetaWindow window;
	int *result;
	DoUndoAlphaBeta(AlphaBeta *s, const SearchMove& md, AlphaBetaWindow w)
	  : searcher(s), moved(md), window(w)
	{
	  assert(P == md.getMove().player());
	}
	void setResultAddress(int *result)
	{
	  this->result = result;
	}
	void operator()(Position /*lastTo*/)
	{
#ifndef NDEBUG
	  const int curLimit = searcher->getCurLimit();
#endif
	  SearchMove best_move;
	  *result = (*searcher).template 
	    alphaBetaSearchAfterMove<P>(moved, window, best_move);
	  assert(curLimit == searcher->getCurLimit());
	}
      };
    } // namespace search
  } // namespace alpha_beta
} // namespace osl

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
int osl::search::AlphaBeta<Eval,MoveGenerator,Table,Recorder,Probabilities>::
alphaBetaSearch(AlphaBetaWindow window, MoveLogProb& bestMove, int limit)
{
  assert(P == base_t::state.getTurn());
  assert(window.alpha() % 2 == 0);
  assert(window.beta() % 2 == 0);
  base_t::rootDepth = history.size();
  base_t::rootLimit = limit;
  assert(base_t::curDepth() == 0);
  base_t::curLimit = limit;

  // まずテーブルを牽く
  SimpleHashRecord *record = base_t::table->find(base_t::state.getHash());
  if (record)
  {
    int tableVal;
    if (AlphaBetaWindowUtil<P,base_t>::isOutOfWindow
	(*record, limit, window, tableVal, base_t::recorder))
    {
      bestMove = record->bestMove.moveLogProb();
      return tableVal;
    }
  }
#ifndef DONT_USE_CHECKMATE
  // 詰将棋を呼んでみる root では沢山呼んでも問題ない
  if (record)
  {
    const int rootCheckmateMax = checkmate::limitToCheckCount(3800);
    int rootCheckmateLimit = rootCheckmateMax - record->checkmateNodes;
    if (rootCheckmateLimit >= 0)
    {
      PathEncoding path(base_t::state.getTurn(), history.size()); // TODO: path 管理
      assert(path.getTurn() == base_t::state.getTurn());
      record->checkmateNodes = rootCheckmateMax;
      const bool my_king_in_check
	= base_t::state.hasEffectBy(alt(P),base_t::state.getKingPosition(P));
      if (my_king_in_check)
      {
	// 相手から王手がかかっている
	base_t::recorder.gotoCheckmateSearch(base_t::state, rootCheckmateLimit);
	const bool lose = base_t::checkmateSearcher.template isLosingState<P>
	  (rootCheckmateLimit, base_t::state, path, record->oracle_age, history.lastMove());
	base_t::recorder.backFromCheckmateSearch();
	if (lose)
	{
	  bestMove = MoveLogProb(Move::PASS(),102);
	  base_t::recordLoseByCheckmate(P, record);
	  return base_t::winValue(alt(P));
	}
      }
      // 詰まされなければ，相手を詰ますことを考える 
      {
	Move checkmateMove;
	unsigned short oracle_age_dummy = 0;
	base_t::recorder.gotoCheckmateSearch(base_t::state, rootCheckmateLimit);
	const bool win = base_t::checkmateSearcher.
	  template isWinningState<P>
	  (rootCheckmateLimit, base_t::state, path, checkmateMove,
	   (record ? record->oracle_age : oracle_age_dummy));
	base_t::recorder.backFromCheckmateSearch();
	if (win)
	{
	  bestMove = MoveLogProb(checkmateMove,103);
	  base_t::recordWinByCheckmate(P, record, checkmateMove);
	  return base_t::winValue(P);
	}
      }
      // 詰めろを考える
      if ((! my_king_in_check)
	  && (! (record->threatmate.isThreatmate())))
      {
	Move threatmate_move;
	unsigned short oracle_age_dummy = 0;

	base_t::state.changeTurn();
	PathEncoding threatmate_path(base_t::state.getTurn());
	base_t::recorder.gotoCheckmateSearch(base_t::state, rootCheckmateLimit);
	const bool threatmate 
	  = base_t::checkmateSearcher.template isWinningState<PlayerTraits<P>::opponent>
	  (rootCheckmateLimit, base_t::state, threatmate_path, threatmate_move,
	   oracle_age_dummy);
	base_t::recorder.backFromCheckmateSearch();
	base_t::state.changeTurn();
	if (threatmate)
	{
	  if (record)
	    record->threatmate.setThreatmate();
	  if (base_t::table->isVerbose())
	    std::cerr << "root threatmate " << threatmate_move << "\n";
	}
      }

    }
  }
#endif

  typedef alpha_beta::AlphaBetaSearchPolicy<AlphaBeta,P>
    ab_policy_t;
  ab_policy_t abPolicy(this, window);
  SearchMove best_search_move;
  base_t::record_stack.push(&record);

  const int result = framework_t::template searchAllMoves<P,ab_policy_t>
    (record, abPolicy, best_search_move);

  base_t::record_stack.pop();
  bestMove = best_search_move.moveLogProb();
  return result;
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
bool osl::search::AlphaBeta<Eval,MoveGenerator,Table,Recorder,Probabilities>::
alphaBetaSearch(const SearchMove& move, 
		AlphaBetaWindow& w, int& baseVal, SearchMove& bestMove)
{
  // 引数のbaseVal は，low fail の場合でもそれらしい最善手を求めるために必要
  assert(w.alpha() % 2 == 0);
  assert(w.beta() % 2 == 0);
  assert(P == move.getMove().player());
  assert(P == base_t::state.getTurn());
  // std::cerr << P << " " << w.beta() << " " << w.alpha() << "\n";
  assert(eval::betterThan(P, w.beta(), w.alpha()));
  assert(! eval::betterThan(P, baseVal, w.alpha()));

  if (! timer.timeLeft())
    throw misc::NoMoreTime();

  typedef alpha_beta::DoUndoAlphaBeta<AlphaBeta,P> helper_t;
  helper_t helper(this, move, w);
  const int value
    = framework_t::template searchWithMove<P,helper_t>(move, helper);

  if (eval::betterThan(P, value, baseVal))
  {
    baseVal = value;
    bestMove = move;
    if (eval::betterThan(P, value, w.alpha()))
    {
      w.alpha() = value;
      if (eval::notLessThan(P, value, w.beta()))
	return true;
    }
  }
  return false;
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
int osl::search::AlphaBeta<Eval,MoveGenerator,Table,Recorder,Probabilities>::
alphaBetaSearchAfterMove(const SearchMove& moved, AlphaBetaWindow w,
			 SearchMove& bestMove)
{
  assert(w.alpha() % 2 == 0);
  assert(w.beta() % 2 == 0);
  assert(alt(P) == base_t::state.getTurn());
  assert((! moved.moveLogProb().validMove()) || (P == moved.getMove().player()));
  assert(eval::betterThan(P, w.beta(), w.alpha()));

  const Player Turn = PlayerTraits<P>::opponent;
  typedef null_window::NullWindowSearchPolicy<AlphaBeta,Turn,false>
    null_policy_t;
  typedef alpha_beta::AlphaBetaSearchPolicy<AlphaBeta,Turn>
    ab_policy_t;

  base_t::null_window.alpha() = w.alpha() + eval::delta(P);
  assert(base_t::null_window.alpha() % 2);
  // null window search
  base_t::recorder.tryMove(moved.moveLogProb(),
			   base_t::null_window.alpha(), base_t::curLimit);
  base_t::curLimit -= moved.getLogProb();
  assert(0 <= base_t::curLimit);

  null_policy_t nullPolicy(this, base_t::nullWindow());
  int val = framework_t::template searchAllMoves<Turn,null_policy_t>
    (moved.record, nullPolicy, bestMove);

  base_t::curLimit += moved.getLogProb();
  base_t::recorder.recordValue(moved.moveLogProb(),
			       val,eval::betterThan(P, val, w.alpha()),
			       base_t::curLimit);

  if (! eval::betterThan(P, val, w.alpha()))
    return val;

  // 最善手を更新したら再探索
  base_t::recorder.retryMove(moved.moveLogProb(), w.alpha(), base_t::curLimit, 1);
  base_t::curLimit -= Probabilities::reSearch;
  assert(0 <= base_t::curLimit);

  ab_policy_t abPolicy(this, w.flipPlayer());
  val = framework_t::template searchAllMoves<Turn,ab_policy_t>
    (moved.record, abPolicy, bestMove);

  base_t::curLimit += Probabilities::reSearch;
  base_t::recorder.recordValue(moved.moveLogProb(), val, 
			       eval::betterThan(P, val, w.alpha()),
			       base_t::curLimit);
  
  return val;
}

/* ------------------------------------------------------------------------- */

#endif /* _ALPHABETA_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
