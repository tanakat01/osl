#ifndef _SEARCH_FRAMEWORK_TCC
#define _SEARCH_FRAMEWORK_TCC

#include "osl/search/searchFramework.h"
#include "osl/search/searchTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/search/quiescenceSearch.h"
#include "osl/search/shouldPromoteCut.h"
#include "osl/move_classifier/pawnDropCheckmate.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/category/categoryListUtil.h"
#include "osl/moveStack.h"
#include "osl/moveLogProbSet.h"
#include "osl/moveLogProbVector.h"
#include "osl/effectUtil.h"
#include "osl/applyMoveWithPath.h"

/* ------------------------------------------------------------------------- */
/*	Constructors							     */
/* ------------------------------------------------------------------------- */

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::SearchFramework<State,MoveGenerator,Table,Recorder,Probabilities>::
SearchFramework(const State& s, checkmate_t& c, MoveStack& h,
		Table *t, const Recorder& r)
  : base_t(r, t), state(s), 
    rootDepth(0), rootLimit(0), curLimit(0),
    checkmateSearcher(c), history(h)
{
}
  
template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::SearchFramework<State,MoveGenerator,Table,Recorder,Probabilities>::
~SearchFramework()
{
}

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
void osl::search::SearchFramework<State,MoveGenerator,Table,Recorder,Probabilities>::
setState(const State& s)
{
  state = s;
  path = PathEncoding(s.getTurn(), history.size());
  killerMoves.clear();
}

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
int osl::search::SearchFramework<State,MoveGenerator,Table,Recorder,Probabilities>::
curDepth() const
{
  return history.size() - rootDepth;
}


namespace osl
{
  namespace search
  {
    namespace framework
    {
      /**
       * category 毎に手を生成し
       * examineMoves を呼ぶためのhelper
       * @param Policy examineMoves の中で実行するコード
       */
      template <typename SearchFramework, Player P, class Policy,
		bool hasRecord>
      struct CategoryHelper
      {
	const Policy& policy;
	MoveLogProb *bestMove;
	int *maxVal;
	MoveLogProbSet *tried;
	CategoryHelper(const Policy& h, MoveLogProb *b, int *m,
		       MoveLogProbSet *t=0)
	  : policy(h), bestMove(b), maxVal(m), tried(t)
	{
	}
	template <bool isKingEscape>
	bool operator()(const char *categoryName, MoveLogProbVector& moves)
	{
	  if (hasRecord)
	  {
	    assert(tried);
	    return (*policy.searcher).template examineMoves<P,Policy,isKingEscape>
	      (categoryName, moves, policy, *bestMove, *maxVal, *tried);
	  }
	  else
	  {
	    return (*policy.searcher).template examineMoves<P,Policy,isKingEscape>
	      (categoryName, moves, policy, *bestMove, *maxVal);
	  }
	}
      };
    } // namespace framework
  } // namespace search
} // namespace osl

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P, class Helper>
void osl::search::SearchFramework<State,MoveGenerator,Table,Recorder,Probabilities>::
searchWithMove(const MoveLogProb& ml, Helper& helper)
{
  const Move move = ml.getMove();
  base_t::recorder.countNode(curLimit);

  assert((!move_classifier::MoveAdaptor<move_classifier::PawnDropCheckmate<P> >
	  ::isMember(state, ml.getMove())));

  history.push(move);
  ApplyMoveWithPath<P>::doUndoMove(state, path, move, helper);
  history.pop();
}

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P, class Policy, bool isKingEscape>
bool osl::search::SearchFramework<State,MoveGenerator,Table,Recorder,Probabilities>::
examineMoves(const char *categoryName, const MoveLogProbVector& moves, 
	     const Policy& policy,
	     MoveLogProb& bestMove, int& maxVal, MoveLogProbSet& triedMoves)
{
  assert(P == state.getTurn());
  base_t::recorder.newCategory(categoryName, curLimit);
  bool tryNext = true;
  for(MoveLogProbVector::const_iterator p=moves.begin(); p!=moves.end(); p++)
  {
    if ((! isKingEscape)
	&& ShouldPromoteCut::canIgnore(p->getMove()))
      continue;
    if (! isKingEscape)
    {
      if (! triedMoves.assignIfBetter(*p, reSearchLimitMargin))
	continue;
    }
    else
    {
      // 王手から逃げる時は全部の手を試さないと勝敗を誤る
      if (! triedMoves.assignIfBetter(*p, 0))
	continue;
    }
    if (tryNext)
    {
      tryNext = (! policy.searchWithMove(*p, maxVal, bestMove));
      assert(tryNext || (! base_t::isWinValue(alt(P),maxVal)));
    }
    // cut する場合でも残りの指手を triedMoves に記録しないと次の
    // メモリテストではまる
  }
  return tryNext;
}

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P, class Policy, bool isKingEscape>
inline 
bool osl::search::SearchFramework<State,MoveGenerator,Table,Recorder,Probabilities>::
examineMoves(const char *categoryName, const MoveLogProbVector& moves, 
	     const Policy& policy, MoveLogProb& bestMove, int& maxVal)
{
  assert(P == state.getTurn());
  base_t::recorder.newCategory(categoryName, curLimit);
  for(MoveLogProbVector::const_iterator p=moves.begin(); p!=moves.end(); p++)
  {
    if ((! isKingEscape)
	&& ShouldPromoteCut::canIgnore(p->getMove()))
      continue;
    if (policy.searchWithMove(*p, maxVal, bestMove))
    {
      assert(! base_t::isWinValue(alt(P),maxVal));
      return false;
    }
  }
  return true;
}

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P, class Policy>
int osl::search::SearchFramework<State,MoveGenerator,Table,Recorder,Probabilities>::
searchAllMoves(const Policy& policy, MoveLogProb& bestMove)
{
  const int MaxLimit = 4096;
  /** limit がこれ以下の詰は信用しない */
  const int LowestCheckmateConfidence = 400;
  assert(curLimit < MaxLimit);
  int maxVal=base_t::minusInfty(P);
  const Player Opponent = PlayerTraits<P>::opponent;
  // 自分の番で相手の王に利きがある => 直前の相手の手が非合法手 => 勝ち
  if (EffectUtil::isKingInCheck(Opponent,state)) {
    maxVal = base_t::winValue(P);
    base_t::recorder.recordLeaf(maxVal, curLimit);
    return maxVal;
  }

  // テーブルにある値を調べる
  const MoveLogProb *bestMoveInTable=0;
  SimpleHashRecord *record = base_t::table->find(state.getHash());
  if (record)
  {
    if (policy.isOutOfWindow(P, *record, curLimit, maxVal, base_t::recorder))
      return maxVal;
      
    assert(maxVal == base_t::minusInfty(P));
    bestMoveInTable = &(record->bestMove);
  }

  /** 詰将棋に渡す深さ root の下だけ大きめに．あまり深い時はoracle だけ */
#if 0
  int checkMateMax
    = (record && (curDepth() == 1))
    ? checkmate::limitToCheckCount(3500)
    : (((curDepth() <= 2) 
	|| (/*Policy::isBestMoveExtension
	      &&*/ ((rootLimit - curLimit) <= 500)
	    && (curDepth() <= 5)))
       ? checkmate::limitToCheckCount(curLimit)
       : 1);
#else
  int checkMateMax = 1;
  if (record && (curDepth() == 1))
    checkMateMax = checkmate::limitToCheckCount(3500);
  else if (record && (curDepth() == 2))
    checkMateMax = 1000;
  else if (record && (curDepth() == 3))
    checkMateMax = 200;
  else if ((curLimit > 0) 	// maybe negative here
	   && (((rootLimit - curLimit) <= 600) || (curDepth() <= 5)))
  {
    assert(static_cast<unsigned int>(curLimit) < 4096);
    checkMateMax = checkmate::limitToCheckCount(curLimit);
  }
#endif
  bestMove = MoveLogProb();	// invalidate

  if (curLimit < 100)
  {
    // 手を生成できそうにないが，王手とテーブルのチェックだけはした
    // 一応シミュレーションも毎回呼ぶ
    goto try_checkmate;
#if 0
    if (checkMateMax > 1)
      goto try_checkmate;
    goto move_generation_failure;
#endif
  }

  // テーブルにある手を試す
  if (bestMoveInTable && validTableMove(state, *bestMoveInTable, curLimit))
  {
    MoveLogProb tryingMove=*bestMoveInTable;
    assert(tryingMove.getLogProb() >= Probabilities_t::tableMove);
    // tryingMove.setLogProbAtMost(Probabilities_t::tableMove);
    if (Policy::isBestMoveExtension)
      tryingMove.setLogProbAtMost(Probabilities_t::reSearch);

    MoveLogProbVector moves;
    moves.push_back(tryingMove);
    const bool tryNext = examineMoves<P,Policy,false>
      ("base_t::table", moves, policy, bestMove, maxVal);
    if (! tryNext)
    {
      assert(bestMove.validMove());
      assert(! base_t::isWinValue(alt(P),maxVal));
      goto register_table;
    }
#if 0
    // aprox re-research
    if (Policy::isBestMoveExtension
	&& (! base_t::isWinValue(alt(P),maxVal)))
      return maxVal;
#endif
  }

  // killer move を試す
  {
    MoveLogProb killerMove = killerMoves[curDepth()];
    if (killerMove.validMove())
    {
      assert(getPlayer(killerMove.getMove()) == state.getTurn());
      assert(getPlayer(killerMove.getMove()) == P);
      assert(killerMove.getLogProb() >= Probabilities_t::killerMove);
      if (Policy::isBestMoveExtension 
	  && (! base_t::isWinValue(alt(P),maxVal)))
	killerMove.setLogProbAtMost(Probabilities_t::reSearch);
      if (ValidMove::isValid(state, killerMove.getMove())
	  && (curLimit>=killerMove.getLogProb()))
      {
	MoveLogProbVector moves;
	moves.push_back(killerMove);
	const bool tryNext = examineMoves<P,Policy,false>
	  ("killer move", moves, policy, bestMove, maxVal);
	if (! tryNext)
	{
	  assert(bestMove.validMove());
	  assert(! base_t::isWinValue(alt(P),maxVal));
	  goto register_table;
	}
      }
#if 0
      // aprox re-research
      if (Policy::isBestMoveExtension
	  && (! base_t::isWinValue(alt(P),maxVal)))
	return maxVal;
#endif
    }
  }

try_checkmate:    
#ifndef DONT_USE_CHECKMATE
  if ((! record) && (checkMateMax > 1))
      record = base_t::table->allocate(state.getHash(), curLimit);
  if (record)
  {
    // 詰将棋はある程度深さが増えたときだけ呼ぶ
    // oracle は試しても良いかもしれないがただではないので試してから
    checkMateMax -= record->checkMateNodes;
    if (checkMateMax <= 0)
      goto check_mate_done;
    record->checkMateNodes += checkMateMax;
  }
  else
  {
    checkMateMax /= 2;		// for safety against multiple calls
  }
  
  // 相手を詰ますことを考える 
  {
    Move checkMateMove=MOVE_INVALID;
    base_t::recorder.gotoCheckMateSearch(state, checkMateMax);
    const bool win = checkmateSearcher.template isWinningState<P>
      (checkMateMax, state, path, checkMateMove);
    base_t::recorder.backFromCheckMateSearch();
    if (win)
    {
      assert(checkMateMove);
      assert(isValid(checkMateMove));
      maxVal= base_t::winValue(P);
      if (! record)
	record = base_t::table->allocate(state.getHash(), curLimit);
      if (record)
	base_t::recordWinByCheckMate(P, record, checkMateMove);
      const MoveLogProb bestMove = MoveLogProb(checkMateMove,100);
      killerMoves.setMove(curDepth(), bestMove, Probabilities_t::killerMove);
      return maxVal;
    }
  }
check_mate_done:
#endif
  if (curLimit < 100)
    goto move_generation_failure;
    
  // 既にテーブルに登録された手を試す
  if (record)
  {
    MoveLogProbVector moves;
    for (MoveLogProbSet::const_iterator p=record->moves.begin(); 
	 p!=record->moves.end(); ++p)
    {
      if (p->getLogProb() <= curLimit)
	moves.push_back(*p);
    }
    // 本当は評価値順に並べたいところ
    moves.sortByProbability();
    const bool tryNext = examineMoves<P,Policy,false>
      ("recorded", moves, policy, bestMove, maxVal);
    if (! tryNext)
    {
      assert(bestMove.validMove());
      assert((! base_t::isWinValue(alt(P),maxVal)));
      if (base_t::isWinValue(alt(P),maxVal))
	goto move_generation_failure;
      goto register_table;
    }
  }

  // カテゴリを順に試す
  {
    if (! record) // 初出の局面で，詰将棋で確保されなかった場合
      record = base_t::table->allocate(state.getHash(), curLimit);

    const category::CategoryEnv env(&state, curLimit, &history);
    bool cutOccured;
    if (record) 
    {
      if (record->limitOfMoves + reSearchLimitMargin < curLimit)
	record->usedCategories.clear();
      cutOccured = CategoryListUtil::forEachCategory
	(MoveGenerator(), env,
	 framework::CategoryHelper<SearchFramework,P,Policy,true>
	 (policy, &bestMove, &maxVal, &record->moves),
	 record->usedCategories);
      record->limitOfMoves = curLimit;
    }
    else
    {
      cutOccured = CategoryListUtil::forEachCategory
	(MoveGenerator(), env,
	 framework::CategoryHelper<SearchFramework,P,Policy,false>
	 (policy, &bestMove, &maxVal));
    }
      
    if (! bestMove.validMove())
    {
      assert(! cutOccured);
      // cutOccured でも以下の場合はここに来る
      // (1) 王手がかかっていて，
      // (2) よそで作った kingEscapeMoves が存在
      // (3) reSearchLimitMargin 以内で今回作ったものが無駄になった
      //     9/26 対策
      goto move_generation_failure;
    }
  }
  if (base_t::isWinValue(alt(P),maxVal)
      && curLimit < LowestCheckmateConfidence)
  {
    // 詰将棋以外の負けの手は，手生成失敗かもしれない
    goto move_generation_failure;
  }
register_table:
  assert(bestMove.validMove());
  assert((! base_t::isWinValue(alt(P),maxVal))
	 || (curLimit >= LowestCheckmateConfidence));
  assert(eval_t::isEvalValueConsistent(maxVal));

  if (! record) // killer move から飛んでくることがあるので．あとで整理
    record = base_t::table->allocate(state.getHash(), curLimit);
  if (record)
    policy.recordToTable(P, record, curLimit, bestMove, maxVal);

  killerMoves.setMove(curDepth(), bestMove, Probabilities_t::killerMove);
  return maxVal;
move_generation_failure:
  // 手を生成できなかった
  // limit が 100 未満だった場合と，以上だったが move generator が limit 以下の手を生成できなかった場合ここに来る
#if DONT_USE_QUIESCENCESEARCH
  maxVal = state.template computeValWithTakeBack<Opponent>
    (getTo(history.lastMove())); 
#else
  typedef QuiescenceSearch<typename State::hash_state_t,eval_t,checkmate_t> qsearcher_t;
  qsearcher_t qs(path, state, *base_t::table, &checkmateSearcher);
  maxVal = qs.template search<P>
    (policy.window(), state.getEval(), getTo(history.lastMove()));
#endif
#if 0
  if (base_t::isWinValue(alt(P),maxVal))
    history.dump();
#endif
  base_t::recorder.recordTerminal(maxVal, curLimit);
  if (record)
    policy.recordToTable(P, record, curLimit, MoveLogProb(), maxVal);
  assert(eval_t::isEvalValueConsistent(maxVal));
  return maxVal;
}

/* ------------------------------------------------------------------------- */

#endif /* _SEARCH_FRAMEWORK_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
