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
#include "osl/container/moveStack.h"
#include "osl/container/moveLogProbSet.h"
#include "osl/container/moveLogProbVector.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/apply_move/applyMoveWithPath.h"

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
	MoveLogProb *best_move;
	int *max_val;
	MoveLogProbSet *tried;
	CategoryHelper(const Policy& h, MoveLogProb *b, int *m,
		       MoveLogProbSet *t=0)
	  : policy(h), best_move(b), max_val(m), tried(t)
	{
	}
	template <bool isKingEscape>
	bool operator()(const char *category_name, MoveLogProbVector& moves)
	{
	  if (hasRecord)
	  {
	    assert(tried);
	    return (*policy.searcher).template examineMoves<P,Policy,isKingEscape>
	      (category_name, moves, policy, *best_move, *max_val, *tried);
	  }
	  else
	  {
	    return (*policy.searcher).template examineMoves<P,Policy,isKingEscape>
	      (category_name, moves, policy, *best_move, *max_val);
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
template <osl::Player Turn, class Policy, bool isKingEscape>
bool osl::search::SearchFramework<State,MoveGenerator,Table,Recorder,Probabilities>::
examineMoves(const char *category_name, const MoveLogProbVector& moves, 
	     const Policy& policy,
	     MoveLogProb& best_move, int& max_val, MoveLogProbSet& triedMoves)
{
  assert(Turn == state.getTurn());
  base_t::recorder.newCategory(category_name, curLimit);
  bool try_next = true;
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
    if (try_next)
    {
      try_next = (! policy.searchWithMove(*p, max_val, best_move));
      assert(try_next || (! base_t::isWinValue(alt(Turn),max_val)));
    }
    // cut する場合でも残りの指手を triedMoves に記録しないと次の
    // メモリテストではまる
  }
  return try_next;
}

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player Turn, class Policy, bool isKingEscape>
inline 
bool osl::search::SearchFramework<State,MoveGenerator,Table,Recorder,Probabilities>::
examineMoves(const char *category_name, const MoveLogProbVector& moves, 
	     const Policy& policy, MoveLogProb& best_move, int& max_val)
{
  assert(Turn == state.getTurn());
  base_t::recorder.newCategory(category_name, curLimit);
  for(MoveLogProbVector::const_iterator p=moves.begin(); p!=moves.end(); p++)
  {
    if ((! isKingEscape)
	&& ShouldPromoteCut::canIgnore(p->getMove()))
      continue;
    if (policy.searchWithMove(*p, max_val, best_move))
    {
      if (base_t::isWinValue(alt(Turn),max_val))
      {
	std::cerr << state << category_name << " " << moves << "\n";
	history.dump();
      }
      assert(! base_t::isWinValue(alt(Turn),max_val));
      return false;
    }
  }
  return true;
}

template <typename State,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P, class Policy>
int osl::search::SearchFramework<State,MoveGenerator,Table,Recorder,Probabilities>::
searchAllMoves(const Policy& policy, MoveLogProb& best_move)
{
#ifndef NDEBUG
  const int MaxLimit = 4096;
#endif
  assert(curLimit < MaxLimit);
  int max_val=base_t::minusInfty(P);
  const Player Opponent = PlayerTraits<P>::opponent;
  // 自分の番で相手の王に利きがある => 直前の相手の手が非合法手 => 勝ち
  if (EffectUtil::isKingInCheck(Opponent,state)) {
    max_val = base_t::winValue(P);
    base_t::recorder.recordLeaf(max_val, curLimit);
    return max_val;
  }

  // テーブルにある値を調べる
  const MoveLogProb *best_move_in_table=0;
  SimpleHashRecord *record = base_t::table->find(state.getHash());
  if (record)
  {
    if (policy.isOutOfWindow(P, *record, curLimit, max_val, base_t::recorder))
      return max_val;
      
    assert(max_val == base_t::minusInfty(P));
    best_move_in_table = &(record->bestMove);
  }

  /** 詰将棋に渡す深さ root の下だけ大きめに．あまり深い時はoracle だけ */
#if 0
  int checkmateMax
    = (record && (curDepth() == 1))
    ? checkmate::limitToCheckCount(3500)
    : (((curDepth() <= 2) 
	|| (/*Policy::isBestMoveExtension
	      &&*/ ((rootLimit - curLimit) <= 500)
	    && (curDepth() <= 5)))
       ? checkmate::limitToCheckCount(curLimit)
       : 1);
#else
  int checkmateMax = 1;
  if (rootLimit >= 800)
  {
    if (record && (curDepth() == 1))
      checkmateMax = checkmate::limitToCheckCount(3500);
    else if (record && (curDepth() == 2))
      checkmateMax = 1000;
    else if (record && (curDepth() == 3))
      checkmateMax = 200;
    else if ((curLimit > 0) 	// maybe negative here
	     && (((rootLimit - curLimit) <= 600) || (curDepth() <= 5)))
    {
      assert(static_cast<unsigned int>(curLimit) < 4096);
      checkmateMax = checkmate::limitToCheckCount(curLimit);
    }
  }
#endif
  best_move = MoveLogProb();	// invalidate

  if (curLimit < 100)
  {
    // 手を生成できそうにないが，王手とテーブルのチェックだけはした
    // 一応シミュレーションも毎回呼ぶ
    goto try_checkmate;
#if 0
    if (checkmateMax > 1)
      goto try_checkmate;
    goto move_generation_failure;
#endif
  }

  // テーブルにある手を試す
  if (best_move_in_table && validTableMove(state, *best_move_in_table, curLimit))
  {
    MoveLogProb trying_move=*best_move_in_table;
    assert(trying_move.getLogProb() >= Probabilities_t::tableMove);
    // trying_move.setLogProbAtMost(Probabilities_t::tableMove);
    if (Policy::isBestMoveExtension)
      trying_move.setLogProbAtMost(Probabilities_t::reSearch);

    MoveLogProbVector moves;
    moves.push_back(trying_move);
    const bool try_next = examineMoves<P,Policy,false>
      ("table", moves, policy, best_move, max_val);
    if (! try_next)
    {
      assert(best_move.validMove());
      assert(! base_t::isWinValue(alt(P),max_val));
      goto register_table;
    }
#if 0
    // aprox re-research
    if (Policy::isBestMoveExtension
	&& (! base_t::isWinValue(alt(P),max_val)))
      return max_val;
#endif
  }

  // killer move を試す
  {
    MoveLogProb killerMove = killerMoves[curDepth()];
    if (killerMove.validMove())
    {
      assert(killerMove.getMove().player() == state.getTurn());
      assert(killerMove.getMove().player() == P);
      assert(killerMove.getLogProb() >= Probabilities_t::killerMove);
      if (Policy::isBestMoveExtension 
	  && (! base_t::isWinValue(alt(P),max_val)))
	killerMove.setLogProbAtMost(Probabilities_t::reSearch);
      if (ValidMove::isValid(state, killerMove.getMove())
	  && (curLimit>=killerMove.getLogProb()))
      {
	MoveLogProbVector moves;
	moves.push_back(killerMove);
	const bool try_next = examineMoves<P,Policy,false>
	  ("killer move", moves, policy, best_move, max_val);
	if (! try_next)
	{
	  assert(best_move.validMove());
	  assert(! base_t::isWinValue(alt(P),max_val));
	  goto register_table;
	}
      }
#if 0
      // aprox re-research
      if (Policy::isBestMoveExtension
	  && (! base_t::isWinValue(alt(P),max_val)))
	return max_val;
#endif
    }
  }

try_checkmate:    
#ifndef DONT_USE_CHECKMATE
  if ((! record) && (checkmateMax > 1))
      record = base_t::table->allocate(state.getHash(), curLimit);
  if (record)
  {
    // 詰将棋はある程度深さが増えたときだけ呼ぶ
    // oracle は試しても良いかもしれないがただではないので試してから
    checkmateMax -= record->checkmateNodes;
    if (checkmateMax <= 0)
      goto checkmate_done;
    record->checkmateNodes += checkmateMax;
  }
  else
  {
    checkmateMax /= 2;		// for safety against multiple calls
  }
  
  // 相手を詰ますことを考える 
  {
    Move checkmateMove=Move::PASS();
    unsigned short oracle_age_dummy = 0;
    base_t::recorder.gotoCheckmateSearch(state, checkmateMax);
    const bool win = checkmateSearcher.template isWinningState<P>
      (checkmateMax, state, path, checkmateMove, 
       (record ? record->oracle_age : oracle_age_dummy), history.lastMove());
    base_t::recorder.backFromCheckmateSearch();
    if (win)
    {
      assert(checkmateMove.isValid());
      max_val= base_t::winValue(P);
      if (! record)
	record = base_t::table->allocate(state.getHash(), curLimit);
      if (record)
	base_t::recordWinByCheckmate(P, record, checkmateMove);
      const MoveLogProb best_move = MoveLogProb(checkmateMove,100);
      killerMoves.setMove(curDepth(), best_move, Probabilities_t::killerMove);
      return max_val;
    }
  }
checkmate_done:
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
    const bool try_next = examineMoves<P,Policy,false>
      ("recorded", moves, policy, best_move, max_val);
    if (! try_next)
    {
      assert(best_move.validMove());
      assert((! base_t::isWinValue(alt(P),max_val)));
      if (base_t::isWinValue(alt(P),max_val))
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
	 (policy, &best_move, &max_val, &record->moves),
	 record->usedCategories);
      record->limitOfMoves = curLimit;
    }
    else
    {
      cutOccured = CategoryListUtil::forEachCategory
	(MoveGenerator(), env,
	 framework::CategoryHelper<SearchFramework,P,Policy,false>
	 (policy, &best_move, &max_val));
    }
      
    if (! best_move.validMove())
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
register_table:
  assert(best_move.validMove());
  // 詰将棋以外の負けの手は，手生成失敗かもしれないが，再探索に期待
  // assert(! base_t::isWinValue(alt(P),max_val));
  assert(eval_t::isEvalValueConsistent(max_val));

  if (! record) // killer move から飛んでくることがあるので．あとで整理
    record = base_t::table->allocate(state.getHash(), curLimit);
  if (record)
    policy.recordToTable(P, record, curLimit, best_move, max_val);

  killerMoves.setMove(curDepth(), best_move, Probabilities_t::killerMove);
  return max_val;
move_generation_failure:
  // 手を生成できなかった
  // limit が 100 未満だった場合と，以上だったが move generator が limit 以下の手を生成できなかった場合ここに来る
#if DONT_USE_QUIESCENCESEARCH
  max_val = state.template computeValWithTakeBack<Opponent>
    (history.lastMove().to()); 
#else
  typedef QuiescenceSearch<typename State::hash_state_t,eval_t,checkmate_t> qsearcher_t;
  qsearcher_t qs(path, state, *base_t::table, &checkmateSearcher);
  max_val = qs.template search<P>
    (policy.window(), state.getEval(), history.lastMove());
#endif
  base_t::recorder.recordTerminal(max_val, curLimit);
  if (record)
    policy.recordToTable(P, record, curLimit, MoveLogProb(), max_val);
  assert(eval_t::isEvalValueConsistent(max_val));
  return max_val;
}

/* ------------------------------------------------------------------------- */

#endif /* _SEARCH_FRAMEWORK_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
