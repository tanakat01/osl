#ifndef _SEARCH_FRAMEWORK_TCC
#define _SEARCH_FRAMEWORK_TCC

#include "osl/search/searchFramework.h"
#include "osl/search/searchTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/search/quiescenceSearch.h"
#include "osl/search/shouldPromoteCut.h"
#include "osl/search/searchMoveVector.h"
#include "osl/search/dominanceCheck.h"
#include "osl/search/firstMoveThreatmate.h"
#include "osl/move_classifier/pawnDropCheckmate.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/category/categoryListUtil.h"
#include "osl/record/csa.h"
#include "osl/container/moveStack.h"
#include "osl/container/moveLogProbSet.h"
#include "osl/container/moveLogProbVector.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include <iostream>
/* ------------------------------------------------------------------------- */
/*	Constructors							     */
/* ------------------------------------------------------------------------- */

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
SearchFramework(const state_t& s, checkmate_t& c, MoveStack& h,
		Table *t, const Recorder& r)
  : base_t(r, t), state(s), 
    rootDepth(0), rootLimit(0), curLimit(0),
    checkmateSearcher(c), history(h), path(state.getTurn(), history.size()),
    eval(s)
{
}
  
template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
~SearchFramework()
{
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
bool osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
abort(Move best_move) const
{
  std::cerr << state;
  history.dump();
  const SimpleHashRecord *record = record_stack.lastRecord();
  std::cerr << "best move " << record::csa::show(best_move)
	    << "\n";
  std::cerr << "limit " << curLimit << " " << record << "\n";
  if (record)
  {
    std::cerr << "recorded best move " << record::csa::show(record->bestMove.getMove())
	      << "\n";
    record->moves.dump();
  }
  return false;
}

/* ------------------------------------------------------------------------- */
/*	Methods								     */
/* ------------------------------------------------------------------------- */

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
void osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
setState(const state_t& s, SimpleHashRecord **parent_record)
{
  state = s;
  path = PathEncoding(s.getTurn(), history.size());
  killerMoves.clear();
  repetition_counter.clear();
  repetition_counter.push(s);
  if (parent_record)
    record_stack.push(parent_record);
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
int osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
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
      template <Player P, class Policy, bool hasRecord>
      struct CategoryHelper
      {
	const Policy& policy;
	SearchMove *best_move;
	int *max_val;
	SearchMoveSet *tried;
	CategoryHelper(const Policy& h, SearchMove *b, int *m,
		       SearchMoveSet *t=0)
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

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P, class Helper>
int osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
searchWithMove(const SearchMove& search_move, Helper& helper)
{
  const Move move = search_move.getMove();
  assert(P == move.player());
  const HashKey new_hash = state.getHash().newHashWithMove(move);
  // 千日手確認
  const Sennichite next_sennichite
    = repetition_counter.isAlmostSennichite(new_hash);
  if (next_sennichite.isDraw())
    return base_t::drawValue();
  if (next_sennichite.hasWinner())
    return base_t::loopWinValue(next_sennichite.winner());
  assert(next_sennichite.isNormal());

  // 優越関係確認
  const DominanceCheck::Result has_dominance
    = DominanceCheck::detect(repetition_counter.history(), new_hash);
  if (has_dominance == DominanceCheck::LOSE)
    return base_t::loopWinValue(alt(P));
  if (has_dominance == DominanceCheck::WIN)
    return base_t::loopWinValue(P);

  // 探索
  int result;
  helper.setResultAddress(&result);

  base_t::recorder.countNode(curLimit);

  assert((!move_classifier::MoveAdaptor<move_classifier::PawnDropCheckmate<P> >
	  ::isMember(state, search_move.getMove())));

  history.push(move);
  repetition_counter.push(state, move);
  record_stack.push(&search_move.record);
  
  const eval_t old_eval = eval;
  ApplyMoveOfTurn::doMove(eval, state, move);
  ApplyMoveWithPath<P>::doUndoMove(state, path, move, helper);
  eval = old_eval;

  record_stack.pop();
  repetition_counter.pop();
  history.pop();

  return result;
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player Turn, class Policy, bool isKingEscape>
bool osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
examineMoves(const char *category_name, const MoveLogProbVector& moves, 
	     const Policy& policy,
	     SearchMove& best_move, int& max_val, SearchMoveSet& triedMoves)
{
  assert(Turn == state.getTurn());
  base_t::recorder.newCategory(category_name, curLimit);
  bool try_next = true;
  for (MoveLogProbVector::const_iterator p=moves.begin(); p!=moves.end(); p++)
  {
    SearchMove *next_move = 0;
    if ((! isKingEscape)
	&& ShouldPromoteCut::canIgnore(p->getMove()))
      continue;
    if (! isKingEscape)
    {
      next_move = triedMoves.assignIfBetter(*p, reSearchLimitMargin);
    }
    else
    {
      // 王手から逃げる時は全部の手を試さないと勝敗を誤る
      next_move = triedMoves.assignIfBetter(*p, 0);
    }
    if (! next_move)
      continue;
    if (try_next)
    {
      try_next = (! policy.searchWithMove(*next_move, max_val, best_move));
      assert(try_next || (! base_t::isWinValue(alt(Turn),max_val)));
      // cut する場合でも残りの指手を triedMoves に記録しないと次の
      // 訪問ではまるので return しない
    }
  }
  return try_next;
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player Turn, class Policy>
inline 
bool osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
examineMoves(const char *category_name, const SearchMoveVector& moves, 
	     const Policy& policy, SearchMove& best_move, int& max_val)
{
  assert(Turn == state.getTurn());
  base_t::recorder.newCategory(category_name, curLimit);
  for (SearchMoveVector::const_iterator p=moves.begin(); p!=moves.end(); p++)
  {
    if (policy.searchWithMove(**p, max_val, best_move))
    {
      assert(! base_t::isWinValue(alt(Turn),max_val));
      return false;
    }
  }
  return true;
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player Turn, class Policy, bool isKingEscape>
inline 
bool osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
examineMoves(const char *category_name, const MoveLogProbVector& moves, 
	     const Policy& policy, SearchMove& best_move, int& max_val)
{
  assert(Turn == state.getTurn());
  base_t::recorder.newCategory(category_name, curLimit);
  for(MoveLogProbVector::const_iterator p=moves.begin(); p!=moves.end(); p++)
  {
    if ((! isKingEscape)
	&& ShouldPromoteCut::canIgnore(p->getMove()))
      continue;
    SearchMove next_move(*p);
    if (policy.searchWithMove(next_move, max_val, best_move))
    {
      assert(! base_t::isWinValue(alt(Turn),max_val));
      return false;
    }
  }
  return true;
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P, class Policy>
int osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
searchAllMoves(SimpleHashRecord *& record,
	       const Policy& policy, SearchMove& best_move)
{
  assert(P == state.getTurn());
#ifndef NDEBUG
  const int MaxLimit = 4096;
#endif
  assert(curLimit < MaxLimit);
  assert(curLimit >= 0);
  int max_val=base_t::minusInfty(P);
  const Player Opponent = PlayerTraits<P>::opponent;
  // 自分の番で相手の王に利きがある => 直前の相手の手が非合法手 => 勝ち
  if (EffectUtil::isKingInCheck(Opponent,state)) {
    max_val = base_t::winValue(P);
    return max_val;
  }

  if (! record)
    record = base_t::table->allocate(state.getHash(), curLimit);
  const SimpleHashRecord *parent = record_stack.lastRecord(1);
  const SearchMove *best_move_in_table=0;
  // テーブルにある値を調べる
  if (record)
  {
    const TableHit hit = policy.isOutOfWindow(P, *record, curLimit, max_val, base_t::recorder);
    if (hit == LOWER_HIT)
      return max_val;
#ifndef DONT_USE_CHECKMATE
    assert(record);
    // try simulation or simple checkmate search
    int additional_limit = 0;		// simulation only
    if (parent && parent->threatmate.maybeThreatmate())
      additional_limit = 100;
    Move checkmate_move=Move::PASS();
    base_t::recorder.gotoCheckmateSearch(state, additional_limit);
    const bool win = checkmateSearcher.template isWinningState<P>
      (additional_limit, state, path, checkmate_move, record->oracle_age, 
       history.lastMove());
    base_t::recorder.backFromCheckmateSearch();
    if (win)
    {      
      assert(checkmate_move.isValid());
      max_val= base_t::winValue(P);
      base_t::recordWinByCheckmate(P, record, checkmate_move);
      const MoveLogProb best_move = MoveLogProb(checkmate_move,100);
      killerMoves.setMove(curDepth(), best_move, Probabilities_t::killerMove);
      return max_val;
    }
#endif
    if (hit == UPPER_HIT) 
      return max_val;
    assert(hit == NO_HIT);
    assert(max_val == base_t::minusInfty(P));
    best_move_in_table = &(record->bestMove);
  }

  /** 詰将棋に渡す深さ root の下だけ大きめに．あまり深い時はoracle だけ */
  int checkmateMax = 1;
  best_move = SearchMove();	// invalidate
  if (curLimit < 100)
  {
    // 手を生成できそうにないが，王手とテーブルのチェックだけはした
    // シミュレーション済
    goto move_generation_failure;
  }
  // 探索前に ThreatmateState を設定
  if (record && (! record->threatmate.maybeThreatmate()) && parent)
  {
    const bool in_check = EffectUtil::isKingInCheck(P, state);
    record->threatmate = parent->threatmate.newStatus(in_check);
  }

  // テーブルにある手を試す
  if (best_move_in_table
      && base_t::validTableMove(state, best_move_in_table->moveLogProb(), 
				curLimit))
  {
    MoveLogProb ml=best_move_in_table->moveLogProb();
    assert(ml.getLogProb() >= Probabilities_t::tableMove);
    if (Policy::isBestMoveExtension)
      ml.setLogProbAtMost(Probabilities_t::reSearch);
    SearchMove trying_move(ml, best_move_in_table->record);
    SearchMoveVector moves;
    moves.push_back(&trying_move);
    const bool try_next = examineMoves<P,Policy>
      ("table", moves, policy, best_move, max_val);
    if (! try_next)
    {
      assert(best_move.validMove());
      assert(! base_t::isWinValue(alt(P),max_val));
      goto register_table;
    }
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
    }
  }

#ifndef DONT_USE_CHECKMATE
  if (rootLimit >= 800)
  {
    int depth = curDepth();
    if (record && record->threatmate.mayHaveCheckmate())
      --depth;
    if (record && (depth <= 1))
      checkmateMax = checkmate::limitToCheckCount(3500);
    else if (record && (depth == 2))
      checkmateMax = 1000;
    else if (record && (depth == 3))
      checkmateMax = 200;
    else if (((rootLimit - curLimit) <= 600) || (depth <= 5))
    {
      assert(static_cast<unsigned int>(curLimit) < 4096);
      checkmateMax = checkmate::limitToCheckCount(curLimit);
    }
  }
  if (record)
  {
    // 詰将棋はある程度深さが増えたときだけ呼ぶ
    checkmateMax -= record->checkmateNodes;
    if (checkmateMax <= 0)
      goto checkmate_done;
    else
      record->checkmateNodes += checkmateMax;
  }
  else
  {
    checkmateMax /= 2;		// for safety against multiple calls
  }
  
  // 相手を詰ますことを考える 
  {
    Move checkmate_move=Move::PASS();
    unsigned short oracle_age_dummy = 0;
    base_t::recorder.gotoCheckmateSearch(state, checkmateMax);
    const bool win = checkmateSearcher.template isWinningState<P>
      (checkmateMax, state, path, checkmate_move, 
       (record ? record->oracle_age : oracle_age_dummy), history.lastMove());
    base_t::recorder.backFromCheckmateSearch();
    if (win)
    {
      assert(checkmate_move.isValid());
      max_val= base_t::winValue(P);
      if (record)
	base_t::recordWinByCheckmate(P, record, checkmate_move);
      const MoveLogProb best_move(checkmate_move,100);
      killerMoves.setMove(curDepth(), best_move, Probabilities_t::killerMove);
      return max_val;
    }
  }
  // 詰めろを考える
  if ((curDepth() == 1)
      && (! EffectUtil::isKingInCheck(P, state))
      && (! (record && record->threatmate.isThreatmate()))
      && (FirstMoveThreatmate::isMember(history.lastMove(),
					state.getKingPosition(P))))
  {
    Move threatmate_move;
    unsigned short oracle_age_dummy = 0;

    state.changeTurn();
    PathEncoding threatmate_path(state.getTurn());
    base_t::recorder.gotoCheckmateSearch(state, checkmateMax);
    const bool threatmate
      = checkmateSearcher.template isWinningState<PlayerTraits<P>::opponent>
      (checkmateMax, state, threatmate_path, threatmate_move, oracle_age_dummy);
    base_t::recorder.backFromCheckmateSearch();
    state.changeTurn();
    if (threatmate)
    {
      if (record)
	record->threatmate.setThreatmate();
      if (base_t::table->isVerbose())
	std::cerr << "threatmate by " << record::csa::show(threatmate_move)
		  << " after " << record::csa::show(history.lastMove())
		  << "\n";
    }
  }
checkmate_done:
#endif
  if (curLimit < 100)
    goto move_generation_failure;
    
  // 既にテーブルに登録された手を試す
  if (record)
  {
    SearchMoveVector moves;
    assert(record->moves.isValidAll());
    for (SearchMoveSet::const_iterator p=record->moves.begin(); 
	 p!=record->moves.end(); ++p)
    {
      if (p->getLogProb() <= curLimit)
	moves.push_back(&*p);
    }
    // 本当は評価値順に並べたいところ
    moves.sortByProbability();
    const bool try_next
      = examineMoves<P,Policy>("recorded", moves, policy, best_move, max_val);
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
    const category::CategoryEnv env(&state, curLimit, &history);
    bool cutOccured;
    if (record) 
    {
      if (record->limitOfMoves + reSearchLimitMargin < curLimit)
	record->usedCategories.clear();
      cutOccured = CategoryListUtil::forEachCategory
	(MoveGenerator(), env,
	 framework::CategoryHelper<P,Policy,true>
	 (policy, &best_move, &max_val, &record->moves),
	 record->usedCategories);
      record->limitOfMoves = curLimit;
    }
    else
    {
      cutOccured = CategoryListUtil::forEachCategory
	(MoveGenerator(), env,
	 framework::CategoryHelper<P,Policy,false>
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
  assert(eval::isConsistentValue<eval_t>(max_val));

  if (record)
  {
    // 詰将棋以外の負けの手は，手生成失敗かもしれないが，再探索に期待
    if (! base_t::isWinValue(alt(P),max_val))
    {
      killerMoves.setMove(curDepth(), best_move.moveLogProb(),
			  Probabilities_t::killerMove);
    }
    policy.recordToTable(P, record, curLimit, best_move, max_val);
  }
  return max_val;
move_generation_failure:
  // 手を生成できなかった
  // limit が 100 未満だった場合と，以上だったが move generator が limit 以下の手を生成できなかった場合ここに来る
  typedef QuiescenceSearch<hash_state_t,eval_t,checkmate_t> qsearcher_t;
  qsearcher_t qs(path, state, *base_t::table, &checkmateSearcher);
  max_val = qs.template search<P>
    (policy.window(), eval, history.lastMove());

  base_t::recorder.recordTerminal(max_val, curLimit);
  if (record)
  {
    // TODO: 取り合いの指手も登録しておくと次のiterationで得?
    policy.recordToTable(P, record, curLimit, SearchMove(), max_val);
  }
  assert(eval::isConsistentValue<eval_t>(max_val));
  return max_val;
}

/* ------------------------------------------------------------------------- */

#endif /* _SEARCH_FRAMEWORK_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
