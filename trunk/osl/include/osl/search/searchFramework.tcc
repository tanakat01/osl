#ifndef _SEARCH_FRAMEWORK_TCC
#define _SEARCH_FRAMEWORK_TCC

#include "osl/search/searchFramework.h"
#include "osl/search/searchTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/search/quiescenceSearch.h"
#include "osl/search/shouldPromoteCut.h"
#include "osl/search/searchMoveVector.h"
#include "osl/search/dominanceCheck.h"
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
SearchFramework(const HashEffectState& s, checkmate_t& c, MoveStack& h,
		Table *t, const Recorder& r)
  : base_t(r, t), SearchState(s, c, h), eval(s)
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
  return SearchState::abort(best_move);
}

/* ------------------------------------------------------------------------- */
/*	Methods								     */
/* ------------------------------------------------------------------------- */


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
    return base_t::winByLoop(next_sennichite.winner());
  assert(next_sennichite.isNormal());

  // 優越関係確認
  const DominanceCheck::Result has_dominance
    = DominanceCheck::detect(repetition_counter.history(), new_hash);
  if (has_dominance == DominanceCheck::LOSE)
    return base_t::winByLoop(alt(P));
  if (has_dominance == DominanceCheck::WIN)
    return base_t::winByLoop(P);

  // 探索
  int result;
  helper.setResultAddress(&result);

  base_t::recorder.countNode(curLimit());

  assert((!move_classifier::MoveAdaptor<move_classifier::PawnDropCheckmate<P> >
	  ::isMember(state, search_move.getMove())));

  pushBeforeApply(move, &search_move.record);
  
  const eval_t old_eval = eval;
  ApplyMoveOfTurn::doMove(eval, state, move);
  ApplyMoveWithPath<P>::doUndoMove(state, path, move, helper);
  eval = old_eval;

  popAfterApply();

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
  base_t::recorder.newCategory(category_name, curLimit());
  bool try_next = true;
  for (MoveLogProbVector::const_iterator p=moves.begin(); p!=moves.end(); p++)
  {
    SearchMove *next_move = 0;
    if ((! isKingEscape)
	&& ShouldPromoteCut::canIgnore(p->getMove()))
      continue;
    if (! isKingEscape)
    {
      next_move = triedMoves.assignIfBetter(*p, ReSearchLimitMargin);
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
      assert(try_next || (! base_t::isWinValue(alt(Turn),max_val))
	     || abort(best_move.getMove()));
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
  base_t::recorder.newCategory(category_name, curLimit());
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
  base_t::recorder.newCategory(category_name, curLimit());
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
#ifndef NDEBUG
  checkPointSearchAllMoves();
#endif
  assert(P == state.getTurn());
#ifndef NDEBUG
  const int MaxLimit = 4096;
#endif
  assert(curLimit() < MaxLimit);
  assert(curLimit() >= 0);
  int max_val=base_t::minusInfty(P);
  const Player Opponent = PlayerTraits<P>::opponent;
  // 自分の番で相手の王に利きがある => 直前の相手の手が非合法手 => 勝ち
  if (EffectUtil::isKingInCheck(Opponent,state)) {
    max_val = base_t::minusInfty(alt(P));
    return max_val;
  }

  if (! record)
    record = base_t::table->allocate(state.getHash(), curLimit());
  const SimpleHashRecord *parent = record_stack.lastRecord(1);
  SearchMove best_move_in_table;
  // テーブルにある値を調べる
  if (record)
  {
    const TableHit hit = policy.isOutOfWindow(P, *record, curLimit(),
					      max_val, base_t::recorder);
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
    const bool win = checkmate_searcher.template isWinningState<P>
      (additional_limit, state, path, checkmate_move, record->oracle_age, 
       history.lastMove());
    base_t::recorder.backFromCheckmateSearch();
    if (win)
    {      
      assert(checkmate_move.isValid());
      max_val= base_t::winByCheckmate(P);
      base_t::recordWinByCheckmate(P, record, checkmate_move);
      const MoveLogProb best_move = MoveLogProb(checkmate_move,100);
      killer_moves.setMove(curDepth(), best_move, Probabilities_t::killerMove);
      return max_val;
    }
#endif
    if (hit == UPPER_HIT) 
      return max_val;
    assert(hit == NO_HIT);
    assert(max_val == base_t::minusInfty(P));
    best_move_in_table = record->bestMove();
  }

  const bool is_king_is_check = EffectUtil::isKingInCheck(P, state);
  /** 詰将棋に渡す深さ root の下だけ大きめに．あまり深い時はoracle だけ */
  int checkmate_limit = 1;
  best_move = SearchMove();	// invalidate
  if (curLimit() < 100)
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
  if (base_t::validTableMove(state, best_move_in_table.moveLogProb(), 
			     curLimit()))
  {
    MoveLogProb ml=best_move_in_table.moveLogProb();
    assert(ml.getLogProb() >= Probabilities_t::tableMove);
    if (Policy::isBestMoveExtension)
      ml.setLogProbAtMost(Probabilities_t::reSearch);
    SearchMove trying_move(ml, best_move_in_table.record);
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
  if (! is_king_is_check)
  {
    MoveLogProb killerMove = killer_moves[curDepth()];
    if (killerMove.validMove())
    {
      assert(killerMove.getMove().player() == state.getTurn());
      assert(killerMove.getMove().player() == P);
      assert(killerMove.getLogProb() >= Probabilities_t::killerMove);
      if (Policy::isBestMoveExtension 
	  && (! base_t::isWinValue(alt(P),max_val)))
	killerMove.setLogProbAtMost(Probabilities_t::reSearch);
      if (ValidMove::isValid(state, killerMove.getMove())
	  && (curLimit()>=killerMove.getLogProb()))
      {
	MoveLogProbVector moves;
	moves.push_back(killerMove);
	const bool try_next = record 
	  ? (examineMoves<P,Policy,false>
	     ("killer move", moves, policy, best_move, max_val,record->moves()))
	  : (examineMoves<P,Policy,false>
	     ("killer move", moves, policy, best_move, max_val));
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
  if (root_limit >= 600)
  {
    int depth = curDepth();
    if (record && (depth <= 1))
      checkmate_limit = checkmate::limitToCheckCount(3500);
    else if (record && (depth == 2))
      checkmate_limit = 1000;
    else if (record && (depth == 3))
      checkmate_limit = 200;
    else if (((root_limit - curLimit()) <= 600) || (depth <= 5))
    {
      assert(static_cast<unsigned int>(curLimit()) < 4096);
      checkmate_limit = checkmate::limitToCheckCount(curLimit());
    }
    if (record && record->threatmate.mayHaveCheckmate())
      checkmate_limit += std::max(100, checkmate_limit);
  }
  if (record)
  {
    // 詰将棋はある程度深さが増えたときだけ呼ぶ
    checkmate_limit = record->checkmateNodesLeft(checkmate_limit);
    if (checkmate_limit <= 0)
      goto checkmate_done;
  }
  else
  {
    checkmate_limit /= 2;		// for safety against multiple calls
  }
  
  // 相手を詰ますことを考える 
  {
    Move checkmate_move=Move::PASS();
    unsigned short oracle_age_dummy = 0;
    base_t::recorder.gotoCheckmateSearch(state, checkmate_limit);
    const bool win = checkmate_searcher.template isWinningState<P>
      (checkmate_limit, state, path, checkmate_move, 
       (record ? record->oracle_age : oracle_age_dummy), history.lastMove());
    base_t::recorder.backFromCheckmateSearch();
    if (win)
    {
      assert(checkmate_move.isValid());
      max_val= base_t::winByCheckmate(P);
      if (record)
	base_t::recordWinByCheckmate(P, record, checkmate_move);
      const MoveLogProb best_move(checkmate_move,100);
      killer_moves.setMove(curDepth(), best_move, Probabilities_t::killerMove);
      return max_val;
    }
  }
checkmate_done:
  // 詰めろを考える
  if ((! is_king_is_check)
      && (! (record && record->threatmate.isThreatmate()))
      && tryThreatmate())
  {
    int threatmate_limit = std::max(1000-curDepth()*400, 100);
    if (record)
    {
      threatmate_limit = record->threatmateNodesLeft(threatmate_limit);
    }
    else
    {
      threatmate_limit /= 2;		// for safety against multiple calls
    }
    Move threatmate_move;
    unsigned short oracle_age_dummy = 0;

    state.changeTurn();
    PathEncoding threatmate_path(state.getTurn());
    base_t::recorder.gotoCheckmateSearch(state, threatmate_limit);
    const bool threatmate
      = checkmate_searcher.template isWinningState<PlayerTraits<P>::opponent>
      (threatmate_limit, state, threatmate_path, threatmate_move, oracle_age_dummy);
    base_t::recorder.backFromCheckmateSearch();
    state.changeTurn();
    if (threatmate)
    {
      if (record)
	record->threatmate.setThreatmate();
#ifndef NDEBUG
      if (base_t::table->isVerbose() && curDepth() < 4)
      {
	std::cerr << "threatmate by " << record::csa::show(threatmate_move)
		  << " ";
	history.dump(curDepth());
      }
#endif
    }
  }
#endif
  if (curLimit() < 100)
    goto move_generation_failure;
    
  // 既にテーブルに登録された手を試す
  if (record)
  {
    SearchMoveVector moves;
    assert(record->moves().isValidAll());
    for (SearchMoveSet::const_iterator p=record->moves().begin(); 
	 p!=record->moves().end(); ++p)
    {
      if (p->getLogProb() <= curLimit())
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
      goto register_table;
    }
  }

  // カテゴリを順に試す
  {
    const category::CategoryEnv env(&state, curLimit(), &history);
    bool cut_occurred;
    if (record) 
    {
      category::CategoryFlags& category_cache = 
	record->prepareGenerate(curLimit(), ReSearchLimitMargin);
      cut_occurred = CategoryListUtil::forEachCategory
	(MoveGenerator(), env,
	 framework::CategoryHelper<P,Policy,true>
	 (policy, &best_move, &max_val, &record->moves()), category_cache);
    }
    else
    {
      cut_occurred = CategoryListUtil::forEachCategory
	(MoveGenerator(), env,
	 framework::CategoryHelper<P,Policy,false>
	 (policy, &best_move, &max_val));
    }
      
    if (! best_move.validMove())
    {
      assert(! cut_occurred);
      // cut_occurred でも以下の場合はここに来る
      // (1) 王手がかかっていて，
      // (2) よそで作った kingEscapeMoves が存在
      // (3) ReSearchLimitMargin 以内で今回作ったものが無駄になった
      //     9/26 対策
      goto move_generation_failure;
    }
  }

register_table:
  assert(best_move.validMove());
  assert(eval::isConsistentValue(max_val));

  if (record)
  {
    if (base_t::isWinValue(alt(P),max_val))
    {
      // 詰将棋以外でalt(P)の勝 => この局面が必死
      // 手生成失敗かもしれないが，再探索に期待
      max_val = brinkmatePenalty(P, curLimit());
      std::cerr << "brinkmate by alt(P)" << max_val << "\n" << state;
    }
    else
    {
      killer_moves.setMove(curDepth(), best_move.moveLogProb(),
			   Probabilities_t::killerMove);
    }
    policy.recordToTable(P, record, curLimit(), best_move, max_val);
  }
  return max_val;
move_generation_failure:
  // 手を生成できなかった
  // limit が 100 未満だった場合と，以上だったが move generator が limit 以下の手を生成できなかった場合ここに来る
  if (record && record->threatmate.maybeThreatmate())
  {
    // 詰めろがかかっているのに手生成失敗 -> 必死と同じ扱い
    max_val = brinkmatePenalty(P, curLimit());
    std::cerr << "brinkmate by alt(P)" << max_val << "\n" << state;
  }
  else
  {
    typedef QuiescenceSearch<HashEffectState,eval_t,checkmate_t> qsearcher_t;
    qsearcher_t qs(path, state, *base_t::table, &checkmate_searcher);
    max_val = qs.template search<P>
      (policy.window(), eval, history.lastMove());
  }
  base_t::recorder.recordTerminal(max_val, curLimit());
  if (record)
  {
    // TODO: 取り合いの指手も登録しておくと次のiterationで得?
    policy.recordToTable(P, record, curLimit(), SearchMove(), max_val);
  }
  assert(eval::isConsistentValue(max_val));
  return max_val;
}

/* ------------------------------------------------------------------------- */

#endif /* _SEARCH_FRAMEWORK_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
