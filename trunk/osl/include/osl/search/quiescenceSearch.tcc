/* quiescenceSearch.tcc
 */
#ifndef _QUIESCENCESEARCH_TCC
#define _QUIESCENCESEARCH_TCC

#include "osl/search/quiescenceSearch.h"
#include "osl/search/quiescenceLog.h"
#include "osl/search/searchTable.h"
#include "osl/search/shouldPromoteCut.h"
#include "osl/search/simpleHashTable.h"
#include "osl/move_generator/capture.h"
#include "osl/move_generator/escape.h"
#include "osl/move_generator/promote.h"
#include "osl/move_action/store.h"
#include "osl/hash/hashCollision.h"
#include "osl/apply_move/applyMove.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/move_order/captureSort.h"

#include "osl/state/hashEffectState.h"
#include "osl/stat/ratio.h"

namespace osl
{
  namespace search
  {
    template <class QSearch,Player P>
    struct QSearchNextMove
    {
      typedef typename QSearch::eval_t eval_t;
      int& result;
      QSearch *searcher;
      int alpha, beta;
      eval_t ev;
      Move last_move;
      QSearchNextMove(int& r, QSearch *s, int a, int b, eval_t e, Move l)
	: result(r), searcher(s), alpha(a), beta(b), ev(e), last_move(l)
      {
      }
      void operator()(Position)
      {
	result = (*searcher).template search<PlayerTraits<P>::opponent>
	  (beta, alpha, ev, last_move);
      }
    };
    template <class QSearch,Player P>
    struct QSearchNextTakeBack
    {
      typedef typename QSearch::eval_t eval_t;
      int& result;
      QSearch *searcher;
      int alpha, beta;
      eval_t ev;
      Move last_move;
      Piece king_attack_piece;
      QSearchNextTakeBack(int& r, QSearch *s, int a, int b, eval_t e, Move l,
			  Piece k=Piece::EMPTY())
	: result(r), searcher(s), alpha(a), beta(b), ev(e), last_move(l),
	  king_attack_piece(k)
      {
      }
      void operator()(Position)
      {
	result = (*searcher).template takeBackValue<PlayerTraits<P>::opponent>
	  (beta, alpha, ev, last_move, king_attack_piece);
      }
    };

    template <class QSearch, Player P>
    struct QSearchGenerate
    {
      const QSearch *searcher;
      MoveVector& out;
      QSearchGenerate(const QSearch *s, MoveVector& o)
	: searcher(s), out(o)
      {
      }
      void operator()(Piece targetPiece)
      {
	(*searcher).template generateCaptureMoves<P>(targetPiece, out);
      }
    };

    template <class QSearch, Player P>
    struct QSearchGenerateWithCheck
    {
      const QSearch *searcher;
      MoveVector& out;
      Piece dont_capture;
      QSearchGenerateWithCheck(const QSearch *s, MoveVector& o, Piece e)
	: searcher(s), out(o), dont_capture(e)
      {
      }
      void operator()(Piece targetPiece)
      {
	if (targetPiece != dont_capture)
	  (*searcher).template generateCaptureMoves<P>(targetPiece, out);
      }
    };

    template <class QSearch, Player P>
    struct QSearchGenerateAndTakeBack
    {
      QSearch *searcher;
      MoveVector& moves;
      bool result;
      int &threat2, &threat1, beta1, beta2;
      typedef typename QSearch::eval_t eval_t;
      eval_t ev;
      QSearchGenerateAndTakeBack(QSearch *s, MoveVector& o,
				 int& t2, int& t1, int b1, int b2, eval_t e)
	: searcher(s), moves(o), result(false),
	  threat2(t2), threat1(t1), beta1(b1), beta2(b2), ev(e)
      {
      }
      void operator()(Piece targetPiece)
      {
	if (! result)
	{
	  assert(moves.empty());
	  searcher->template generateCaptureMoves<P>(targetPiece, moves);
	  SortCaptureMoves::sortByMovingPiece(moves);
	  result = searcher->template examineTakeBack2<P,false,true>
	    (moves, threat2, threat1, beta1, beta2, ev);
	  moves.clear();
	}
      }
    };
  } // namespace search
} // namespace osl

template <class State, class EvalT, class Checkmate>
template <osl::Player P, osl::Ptype PTYPE, bool has_dont_capture> 
inline
void osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
generateCaptureMoves(MoveVector& moves, Piece dont_capture) const
{
  if (has_dont_capture && dont_capture.isPiece() && (dont_capture.ptype() == PTYPE))
  {
    typedef QSearchGenerateWithCheck<QuiescenceSearch,P> generator_t;
    generator_t generator(this, moves, dont_capture);
    state.template forEachOnBoard<PlayerTraits<P>::opponent,PTYPE,generator_t>
      (generator);
  }
  else
  {
    typedef QSearchGenerate<QuiescenceSearch,P> generator_t;
    generator_t generator(this, moves);
    state.template forEachOnBoard<PlayerTraits<P>::opponent,PTYPE,generator_t>
      (generator);
  }
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P> 
inline
void osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
generateCaptureMoves(Piece target, MoveVector& moves) const
{
  using namespace move_action;
  Store store(moves);
  move_generator::Capture<P>::generate
    (static_cast<const effect_state_t&>(state), target.position(), store);
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P> 
inline
void osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
generatePromotionMoves(MoveVector& moves) const
{
  assert(moves.empty());
  using namespace move_action;
  Store store(moves);
  move_generator::Promote<P,effect_state_t,Store>::generateMoves(state, store);
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P, osl::Ptype PTYPE> 
inline
void osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
generatePromotionPtype(MoveVector& moves) const
{
  assert(moves.empty());
  using namespace move_action;
  Store store(moves);
  move_generator::Promote<P,effect_state_t,Store>
    ::template generateMovesPtype<PTYPE>(state, store);
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P, osl::Ptype PTYPE> 
inline
bool osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
generateAndExamineTakeBack2(MoveVector& moves, int& threat2, int& threat1,
			    int beta1, int beta2, eval_t ev)
{
  typedef QSearchGenerateAndTakeBack<QuiescenceSearch,P> generator_t;
  generator_t generator(this, moves, threat2, threat1, beta1, beta2, ev);
  state.template forEachOnBoard<PlayerTraits<P>::opponent,PTYPE,generator_t>
    (generator);
  return generator.result;
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P, osl::Ptype PTYPE, bool has_record> 
inline
bool osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
examineCapture(QuiescenceRecord *record,
	       int& cur_val, MoveVector& moves, int& alpha, int beta, 
	       eval_t ev, Piece last_move_piece)
{
  assert(alpha % 2);
  assert(beta % 2);

  if (! isRecorded<has_record,Ptype>(record, PTYPE))
  {
    moves.clear();
    if (has_record)
      // 合流があるとTakeBackがPATHにより違うため表に保存する手は全部作る
      generateCaptureMoves<P,PTYPE,false>(moves, last_move_piece);
    else
      generateCaptureMoves<P,PTYPE,true>(moves, last_move_piece);

    SortCaptureMoves::sortByTakeBack(state, moves);

    recordGeneration<has_record>(record, PTYPE, moves);
    return examineMoves<P,has_record,has_record,CAPTURE>
      (record, cur_val, &*moves.begin(), &*moves.end(), alpha, beta, ev,
       last_move_piece.position());
  }
  return false;
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P, bool has_record, bool has_dont_capture, 
	  osl::search::QSearchTraits::MoveType move_type> 
bool osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
examineMoves(QuiescenceRecord *record, int& cur_val, 
	     const Move *first, const Move *last, 
	     int& alpha, int beta, eval_t ev,
	     Position dont_capture)
{
  assert(alpha % 2);
  assert(beta % 2);

  assert(EvalTraits<P>::notLessThan(alpha, cur_val));
  while (first != last)
  {
    eval_t new_ev = ev;
    const Move move = *first++;
    ApplyMoveOfTurn::doMove(new_ev, state, move);

    const Position to = move.to();
    if (has_dont_capture && (to == dont_capture))
      continue;
    const Ptype ptype = move.ptype();
    if ((move_type == CAPTURE) || (move_type == UNKNOWN))
    {
      if (ShouldPromoteCut::canIgnore<P>(ptype, to))
	continue;
    }
    if ((move_type == PROMOTE)
	|| ((move_type == UNKNOWN) && (move.capturePtype() == PTYPE_EMPTY)))
    {
      const int defense = state.countEffect(alt(P),to);
      const int offense = state.countEffect(P,to);
      if (defense > offense)
	continue;		// 成りではあまり乱暴な手は指さない
      if ((defense == offense)
	  && (unpromote(move.ptype()) != PAWN))
	continue;		// TODO: 追加利きを判定
    }
#ifdef QSEARCH_DEBUG
    QuiescenceLog::pushMove(depth(), move);
#endif
    int result;
    QSearchNextMove<QuiescenceSearch,P> 
      helper(result, this, alpha, beta, new_ev, move);
    ApplyMoveWithPath<P>::doUndoMove(state, path, move, helper);
    if (EvalTraits<P>::betterThan(result, cur_val))
    {
      cur_val = result;
      if (EvalTraits<P>::betterThan(result, alpha))
      {
	alpha = result + EvalTraits<P>::delta;
	if (has_record)
	{
	  // 取り合いの結果詰なら本当に詰
	  if (base_t::isWinValue(P, cur_val))
	    record->setLowerBound(SearchTable::CheckmateSpecialDepth, 
				  cur_val, move);
	  else
	  {
	    assert((record->lowerDepth() < depth())
		   || EvalTraits<P>::notLessThan(cur_val, record->lowerBound()));
	    record->setLowerBound(depth(), cur_val, move);
	  }
	}
	if (EvalTraits<P>::notLessThan(result, beta))
	  return true;
      }
    }
  }
  return false;
}

namespace osl
{
  namespace search
  {
    // 汚いので選手権後になんとかする
    inline QuiescenceRecord *qallocate(SimpleHashTable&,
				      const NumEffectState&, int)
    {
      return 0;
    }
    inline QuiescenceRecord *qallocate(SimpleHashTable& table,
				       const HashEffectState& state,
				       int minusDepthFromRoot)
    {
      assert(minusDepthFromRoot <= 0);
      SimpleHashRecord *record = table.allocate(state.getHash(), minusDepthFromRoot);
      return record ? &record->qrecord : 0;
    }
  }
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P, bool has_record>
inline
int osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
staticValue(eval_t ev, int alpha, QuiescenceRecord *record)
{
#if 0
  // 従来の取り合い
  const int cur_val = ev.value();
  return cur_val;
#endif

#ifndef DONT_USE_CHECKMATE
  if (has_record)
  {
    // try simulation if record exists
    Move checkmate_move=Move::INVALID();
 
    state.changeTurn();
    path.pushMove(Move::PASS(P));
    const bool lose = checkmate_searcher->template isWinningStateByOracle
      <PlayerTraits<P>::opponent>
      (state, path, checkmate_move, record->threatmate_oracle.proof);
    path.popMove(Move::PASS(P));
    state.changeTurn();
 
    if (lose)
    {      
      const int result = ev.value() + base_t::threatmatePenalty(P);
      assert(checkmate_move.isValid());
      record->setStaticValue(QuiescenceRecord::EXACT, result);
      return result;
    }
  }
#endif

  if (has_record)
  {
    if (record->staticValueType() == QuiescenceRecord::EXACT)
      return record->staticValue();
    if ((record->staticValueType() == QuiescenceRecord::UPPER_BOUND)
	&& EvalTraits<P>::betterThan(alpha, record->staticValue()))
      return record->staticValue();
  }
  const int eval_alpha = alpha;
  const int result = staticValueWithThreat<P>(ev, eval_alpha);
  if (has_record)
  {
    record->setStaticValue(EvalTraits<P>::betterThan(eval_alpha, result) 
			   ? QuiescenceRecord::UPPER_BOUND
			   : QuiescenceRecord::EXACT,
			   result);
  }
  return result;
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P>
int osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
search(int alpha, int beta, eval_t ev, Move last_move)
{
#ifdef QSEARCH_DEBUG
  if (depthFromRoot() == 0)
    QuiescenceLog::enter(state);
#endif
  ++node_count;
  assert(alpha % 2);
  assert(beta % 2);
  assert(EvalTraits<P>::notLessThan(beta, alpha));
  assert(EvalTraits<P>::notLessThan(alpha, base_t::winThreshold(alt(P))));
  assert(EvalTraits<P>::notLessThan(base_t::winThreshold(P), beta));
  assert(last_move.player() == alt(P));
  
  // 自殺手を手生成でフィルタすると遅くなるので動かしてからチェック
  if (EffectUtil::isKingInCheck(alt(P), state))
    return base_t::winByFoul(P);

  QuiescenceRecord *record = qallocate(table, state, depth()-QSearchTraits::MaxDepth);
  int result;
  if (record)
    result = searchMain<P,true>(record, alpha, beta, ev, last_move);
  else
    result = searchMain<P,false>(0, alpha, beta, ev, last_move);
#ifdef QSEARCH_DEBUG
  QuiescenceLog::node(depth(), alpha, beta, result);
#endif
  return result;
}

template <class State, class EvalT, class Checkmate>
template <bool has_record, class MOVE_TYPE> 
void osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
recordGeneration(QuiescenceRecord *record, MOVE_TYPE type, 
		 const MoveVector& moves)
{
  if (has_record)
  {
    record->addMoves(type, moves);
  }
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P, bool has_record>
int osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
searchMain(QuiescenceRecord *record, 
	   int alpha, int beta, eval_t ev, Move last_move)
{
#ifndef NDEBUG
  static stat::Ratio ratio("QSearch: cut");
#endif
  assert((! has_record) || record);
  assert(alpha % 2);
  assert(beta % 2);

  const Position last_to = last_move.to();

  int cur_val = base_t::winByCheckmate(alt(P));
  if (has_record)
  {
    if (record->lowerDepth() >= depth())
    {
      if (EvalTraits<P>::notLessThan(record->lowerBound(), cur_val))
      {
	cur_val = record->lowerBound();
	if (EvalTraits<P>::betterThan(record->lowerBound(), alpha))
	{
	  alpha  = record->lowerBound() + EvalTraits<P>::delta;
	  if (EvalTraits<P>::betterThan(record->lowerBound(), beta))
	  {
#ifndef NDEBUG
	    ratio.add(true);
#endif
	    return record->lowerBound();
	  }
	}
      }
    }
#ifndef DONT_USE_CHECKMATE
    assert(record);
    // try simulation if record exists
    Move checkmate_move=Move::INVALID();
    const bool win = checkmate_searcher->template isWinningStateByOracle<P>
      (state, path, checkmate_move, record->attack_oracle.proof);
    if (win)
    {      
      const int result = base_t::winByCheckmate(P);
      assert(checkmate_move.isValid());
      record->setLowerBound(SearchTable::CheckmateSpecialDepth, 
			    result, checkmate_move);
      return result;
    }
#endif
    if (record->upperDepth() >= depth())
    {
      if (EvalTraits<P>::betterThan(beta, record->upperBound()))
      {
	beta = record->upperBound() - EvalTraits<P>::delta;
	if (EvalTraits<P>::betterThan(alpha, record->upperBound()))
	{
#ifndef NDEBUG
	  ratio.add(true);
#endif
	  return record->upperBound();
	}
      }
    }
#ifndef NDEBUG
    ratio.add(false);
#endif
  }

  const bool is_king_in_check = EffectUtil::isKingInCheck(P, state);
  MoveVector moves;
  if (is_king_in_check)
  {
    // 王手がかかっている時はきちんと逃げる
    // 打歩詰はdrop の王手が無ければ気にしなくて良い
    if (isRecorded<has_record,QuiescenceFlags::Flags>
	(record, QuiescenceFlags::ESCAPE))
    {
      examineMoves<P,has_record,false,ESCAPE>
	(record, cur_val, &*(record->moves().begin()),&*(record->moves().end()),
	 alpha, beta, ev);
    }
    else
    {
      move_action::Store store(moves);
      GenerateEscape<P>::generate(static_cast<const effect_state_t&>(state),
				  state.template getKingPiece<P>(), store);
      // GenerateEscape は玉で取る手が逃げる手より後回しになることがあるので
      move_order::CaptureSort::sort(moves.begin(), moves.end());
      recordGeneration<has_record,QuiescenceFlags::Flags>
	(record, QuiescenceFlags::ESCAPE, moves);
      examineMoves<P,has_record,false,ESCAPE>
	(record, cur_val, &*moves.begin(), &*moves.end(),alpha, beta, ev);
    }
    if (has_record)
    {
      if (EvalTraits<P>::betterThan(beta, cur_val))
	record->setUpperBound(depth(), cur_val);
    }
    return cur_val;
  }

  assert(! is_king_in_check);
  if (depth() <= 0)
    return takeBackValue<P>(alpha, beta, ev, last_move);
  // 王手でなければパスを認めるので最初に静的評価値を求める
  const int static_value = staticValue<P,has_record>(ev, alpha, record);
#ifdef QSEARCH_DEBUG
  QuiescenceLog::staticValue(depth(), static_value);
#endif
  if (EvalTraits<P>::notLessThan(static_value, cur_val))
  {
    cur_val = static_value;
    if (EvalTraits<P>::betterThan(cur_val, alpha))
    {
      alpha = cur_val + EvalTraits<P>::delta;
      if (has_record)
      {
	assert((record->lowerDepth() < depth())
	       || EvalTraits<P>::notLessThan(cur_val, record->lowerBound()));
	record->setLowerBound(depth(), cur_val, record->bestMove());
      }
      if (EvalTraits<P>::betterThan(cur_val, beta))
	return cur_val;
    }
  }

  // 反映済のはず
  assert(alpha == EvalTraits<P>::max(alpha, cur_val + EvalTraits<P>::delta));
  assert(EvalTraits<P>::notLessThan(beta, alpha));

  Piece last_capture_piece = Piece::EMPTY();
  if (has_record)
  {
    if (record->bestMove().isNormal())
    {
      assert(state.template isAlmostValidMove<false>(record->bestMove()));
      assert(moves.empty());
      moves.push_back(record->bestMove());
      if (examineMoves<P,has_record,false,UNKNOWN>
	  (record, cur_val, &*moves.begin(), &*moves.end(), alpha, beta, ev))
	return cur_val;
      moves.clear();
      last_capture_piece = state.getPieceOnBoard(record->bestMove().to());
    }
    if (examineMoves<P,has_record,false,UNKNOWN>
	(record, cur_val, 
	 &*(record->moves().begin()),&*(record->moves().end()), alpha, beta, ev))
      return cur_val;
  }
  
  // TakeBack 優先
  assert(moves.empty());
  if (((! has_record) || record->moves().empty())
      && (! last_to.isPieceStand()))
  {
    last_capture_piece = state.getPieceOnBoard(last_to);
    generateCaptureMoves<P>(last_capture_piece, moves);
    if (examineMoves<P,has_record,false,CAPTURE>
	(record, cur_val, &*moves.begin(), &*moves.end(),alpha, beta, ev))
      return cur_val;
  }
  // 後は取る手
  if (examineCapture<P,ROOK,has_record>
      (record, cur_val, moves, alpha, beta, ev, last_capture_piece))
    return cur_val;
  if (examineCapture<P,BISHOP,has_record>
      (record, cur_val, moves, alpha, beta, ev, last_capture_piece))
    return cur_val;
  if (examineCapture<P,GOLD,has_record>
      (record, cur_val, moves, alpha, beta, ev, last_capture_piece))
    return cur_val;
  if (examineCapture<P,SILVER,has_record>
      (record, cur_val, moves, alpha, beta, ev, last_capture_piece))
    return cur_val;
  if (examineCapture<P,KNIGHT,has_record>
      (record, cur_val, moves, alpha, beta, ev, last_capture_piece))
    return cur_val;
  if (examineCapture<P,LANCE,has_record>
      (record, cur_val, moves, alpha, beta, ev, last_capture_piece))
    return cur_val;
  if (examineCapture<P,PAWN,has_record>
      (record, cur_val, moves, alpha, beta, ev, last_capture_piece))
    return cur_val;
  if (! isRecorded<has_record,QuiescenceFlags::Flags>
      (record, QuiescenceFlags::PROMOTE))
  {
    moves.clear();
    generatePromotionMoves<P>(moves);
    recordGeneration<has_record>(record, QuiescenceFlags::PROMOTE, moves);
    if (examineMoves<P,has_record,false,PROMOTE>
	(record, cur_val, &*moves.begin(), &*moves.end(), alpha, beta, ev))
      return cur_val;
  }
  // cut しなかった
  assert(EvalTraits<P>::betterThan(beta, cur_val));
#ifndef DONT_USE_CHECKMATE
  // しょうがないので詰将棋 (シミュレーションのみ) を呼ぶ
  {
    Move checkmate_move=Move::INVALID();
    unsigned short oracle_age_dummy = 0;
    const bool win_found 
      = checkmate_searcher->template isWinningStateByOracleLastMove<P>
      (state, path, checkmate_move, last_move, 
       (has_record ? record->attack_oracle.proof_last_move : oracle_age_dummy));
    if (win_found)
    {
      const int result = base_t::winByCheckmate(P);
      assert(checkmate_move.isValid());
      if (! has_record)
	record = qallocate(table, state, 0);
      if (has_record || record)
	record->setLowerBound(SearchTable::CheckmateSpecialDepth, 
			      result, checkmate_move);
      return result;
    }
  }
#endif

  if (has_record)
  {
    if (EvalTraits<P>::betterThan(beta, cur_val))
      record->setUpperBound(depth(), cur_val);
  }
  return cur_val;
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P>
bool osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
examineTakeBack(const MoveVector& moves,
		int& cur_val, int& alpha, int beta, eval_t ev,
		Piece king_attack_piece)
{
  assert(alpha % 2);
  assert(beta % 2);
  assert(EvalTraits<P>::betterThan(alpha, cur_val));
  assert(EvalTraits<P>::notLessThan(beta, alpha));
  for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
  {
    if (ShouldPromoteCut::canIgnore<P>(p->ptype(), p->to()))
      continue;

#ifdef QSEARCH_DEBUG
    QuiescenceLog::pushMove(depth(), *p);
#endif
    eval_t new_ev = ev;
    ApplyMoveOfTurn::doMove(new_ev, state, *p);
    if (! EvalTraits<P>::notLessThan(new_ev.value(), cur_val))
      continue;

    int result;
    QSearchNextTakeBack<QuiescenceSearch,P> 
      helper(result, this, alpha, beta, new_ev, *p, king_attack_piece);
    // 表を使わないのでcast
    ApplyMoveWithPath<P>::doUndoMove(static_cast<effect_state_t&>(state), 
				     path, *p, helper);

    // 安い順にsortしたので一直線に読む 王手回避はする
    if (! base_t::isWinValue(alt(P), result))
    {
      cur_val = EvalTraits<P>::max(cur_val, result);
      return EvalTraits<P>::notLessThan(result, beta);
    }
  }
  assert(EvalTraits<P>::betterThan(beta, cur_val));
  return false;
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P, bool calm_move_only, bool first_nolmal_move_only>
bool osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
examineTakeBack2(const MoveVector& moves,
		 int& threat2, int& threat1, int beta1, int beta2, eval_t ev)
{
  assert(beta1 % 2);
  assert(beta2 % 2);
  assert(EvalTraits<P>::notLessThan(threat1, threat2));	// threat1 >= threat2
  assert(EvalTraits<P>::betterThan(beta1, threat1)); // beta1 > threat1
  assert(EvalTraits<P>::betterThan(beta2, threat2)); // beta2 > threat2
  assert(EvalTraits<P>::notLessThan(beta1, beta2)); // beta1 >= beta2
  int best_value = threat2;
  for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
  {
    const Position to = p->to();
    if (ShouldPromoteCut::canIgnore<P>(p->ptype(), to))
      continue;
    if (calm_move_only 
	&& (state.countEffect(alt(P),to) > state.countEffect(P,to)))
      continue;
#ifdef QSEARCH_DEBUG
    QuiescenceLog::pushMove(depth(), *p);
#endif
    eval_t new_ev = ev;
    ApplyMoveOfTurn::doMove(new_ev, state, *p);
    if (! EvalTraits<P>::betterThan(new_ev.value(), best_value))
      continue;

    const int beta = EvalTraits<P>::notLessThan(threat1, beta2) ? beta2 : beta1;
    int result;
    QSearchNextTakeBack<QuiescenceSearch,P> 
      helper(result, this, threat2+EvalTraits<P>::delta, beta, new_ev, *p);
    ApplyMoveWithPath<P>::doUndoMove(static_cast<effect_state_t&>(state), 
				     path, *p, helper);

    // first_nolmal_move_only:安い順にsortしたので一直線に読む (王手回避はする)
    if (base_t::isWinValue(alt(P), result))
      continue;

    // 終了処理
    if (EvalTraits<P>::betterThan(result, best_value))
    {
      best_value = result;
      if (EvalTraits<P>::notLessThan(best_value, threat1))
      {
	threat2 = threat1;
	threat1 = best_value;
	const bool cut = (EvalTraits<P>::betterThan(threat1, beta1)
			  || EvalTraits<P>::betterThan(threat2, beta2));
	if (first_nolmal_move_only || cut)
	  return cut;
      } 
      else 
      {
	assert(EvalTraits<P>::notLessThan(best_value, threat2));
	threat2 = best_value;
	const bool cut = EvalTraits<P>::betterThan(threat2, beta2);
	if (first_nolmal_move_only || cut)
	  return cut;
      }
    }
    if (first_nolmal_move_only)
      break;
  }
  // まともな手が無かった場合
  return false;
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P>
int osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
takeBackValue(int alpha, int beta, eval_t ev, Move last_move, Piece last_attack_piece)
{
  assert(alpha % 2);
  assert(beta % 2);
  
  ++node_count;
  assert(EvalTraits<P>::notLessThan(beta, alpha));
  if (EffectUtil::isKingInCheck(alt(P), state))
    return base_t::winByFoul(P);

  const Position last_to = last_move.to();
  MoveVector moves;
  const Piece last_move_piece = state.getPieceOnBoard(last_to);
  const Piece king_attack_piece = EffectUtil::kingAttackPiece(P, state);
  int cur_val;
  if (king_attack_piece != Piece::EMPTY())
  {
    MoveVector escapes;		// 王手回避
    cur_val = base_t::winByCheckmate(alt(P));
    move_action::Store store(escapes);
    move_generator::Escape<P,effect_state_t,move_action::Store>::
      generateKingEscape(state, last_move, store);
    Position last_drop_to = Position::STAND();
    for (MoveVector::const_iterator p=escapes.begin(); p!=escapes.end(); ++p)
    {
      const Position to = p->to();
      if (to == last_to)
      {
	moves.push_back(*p);
      }
      else if (p->ptype() == KING)
      {
	cur_val = ev.value();	// KFEND 流: 逃げる場所があれば良しとする
      }
      else 
      {
	// KFEND 流と違うが無駄合かどうか検証．
	const int attack_count = state.countEffect2(alt(P),to);
	const int defense_count = state.countKingEffect(P,to);
	if (p->isDrop())
	{
	  if (attack_count > defense_count)
	  {
	    // 攻方がdrop の王手をかけないので合駒は1手で充分
	    if (to != last_drop_to)
	    {
	      last_drop_to = to;
	      moves.push_back(*p);
	    }
	  }
	  else
	  {
	    cur_val = ev.value(); // 自分の利きが充分なら良いとする
	  }
	}
	else
	{
	  // 移動合
	  if (attack_count > defense_count-1)
	    moves.push_back(*p);
	  else
	    cur_val = ev.value(); // 自分の利きが充分なら良いとする
	}
      }
    }
  }
  else
  {
    cur_val = ev.value();
    if (EvalTraits<P>::betterThan(cur_val, beta)) // generate の省略
      return cur_val;
    generateCaptureMoves<P>(last_move_piece, moves);
  }
  if (EvalTraits<P>::betterThan(cur_val, alpha))
  {
    alpha = cur_val + EvalTraits<P>::delta;
    if (EvalTraits<P>::betterThan(cur_val, beta))
      return cur_val;
  }
  if (last_attack_piece != Piece::EMPTY())
    // 無駄合対策で，前に王手をかけた駒優先
    SortCaptureMoves::sortBySpecifiedPiece(moves, last_attack_piece.position());
  else
    SortCaptureMoves::sortByMovingPiece(moves);

  assert(EvalTraits<P>::betterThan(alpha, cur_val));
  if (examineTakeBack<P>(moves, cur_val, alpha, beta, ev, king_attack_piece))
    return cur_val;
  
  // cut しなかった
  return cur_val;
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P>
int osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
staticValueWithThreat(eval_t ev, int alpha)
{
  assert(alpha % 2);
  assert(! EffectUtil::isKingInCheck(P, state));
  const int static_value = ev.value();
  if (EvalTraits<P>::notLessThan(alpha, static_value))
    return static_value;
  const Player O = PlayerTraits<P>::opponent;

  const int o_beta1
    = (EvalTraits<O>::min(base_t::winByCheckmate(O),
			  static_value - FirstThreat*(static_value - alpha))
       - EvalTraits<O>::delta);
  const int o_beta2
    = (EvalTraits<O>::min(base_t::winByCheckmate(O),
			  static_value - SecondThreat*(static_value - alpha))
       - EvalTraits<O>::delta);

  int threat1 = static_value;
  int threat2 = static_value;
  
  assert(state.getTurn() == P);
  state.changeTurn();
  path.pushMove(Move::PASS(P));

  assert(! EffectUtil::isKingInCheck(O, state));

  assert(EvalTraits<O>::betterThan(o_beta1, threat1));
  assert(EvalTraits<O>::betterThan(o_beta2, threat1));
  assert(EvalTraits<O>::notLessThan(o_beta1, o_beta2));
  MoveVector moves;
  if (generateAndExamineTakeBack2<O,ROOK>(moves, threat2, threat1, o_beta1, o_beta2, ev))
    goto finish;
  if (generateAndExamineTakeBack2<O,BISHOP>(moves, threat2, threat1, o_beta1, o_beta2, ev))
    goto finish;
  if (generateAndExamineTakeBack2<O,GOLD>(moves, threat2, threat1, o_beta1, o_beta2, ev))
    goto finish;
  if (generateAndExamineTakeBack2<O,SILVER>(moves, threat2, threat1, o_beta1, o_beta2, ev))
    goto finish;
  if (generateAndExamineTakeBack2<O,KNIGHT>(moves, threat2, threat1, o_beta1, o_beta2, ev))
    goto finish;
  if (generateAndExamineTakeBack2<O,LANCE>(moves, threat2, threat1, o_beta1, o_beta2, ev))
    goto finish;

  // 成る手は飛車と角と歩だけ
  generatePromotionPtype<O,ROOK>(moves);
  if (examineTakeBack2<O,true,false>(moves, threat2, threat1, o_beta1, o_beta2, ev))
    goto finish;
  moves.clear();
  generatePromotionPtype<O,BISHOP>(moves);
  if (examineTakeBack2<O,true,false>(moves, threat2, threat1, o_beta1, o_beta2, ev))
    goto finish;
  moves.clear();
  generatePromotionPtype<O,PAWN>(moves);
  if (examineTakeBack2<O,true,false>(moves, threat2, threat1, o_beta1, o_beta2, ev))
    goto finish;
  moves.clear();

  if (generateAndExamineTakeBack2<O,PAWN>(moves, threat2, threat1, o_beta1, o_beta2, ev))
    goto finish;
finish:
  path.popMove(Move::PASS(P));
  state.changeTurn();

  const int result1 = (static_value - (static_value - threat1)/FirstThreat);
  const int result2 = (static_value - (static_value - threat2)/SecondThreat);

  const int result = EvalTraits<O>::max(result1, result2) & (~0x1);
  return result;
}

#endif /* _QUIESCENCESEARCH_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
