/* quiescenceSearch.tcc
 */
#ifndef _QUIESCENCESEARCH_TCC
#define _QUIESCENCESEARCH_TCC

#include "osl/search/quiescenceSearch.h"
#include "osl/search/shouldPromoteCut.h"
#include "osl/search/simpleHashTable.h"
#include "osl/move_generator/capture.h"
#include "osl/move_generator/escape.h"
#include "osl/move_generator/promote.h"
#include "osl/move_classifier/check.h"
#include "osl/move_action/store.h"
#include "osl/moveVector.h"
#include "osl/applyMove.h"
#include "osl/effectUtil.h"
#include "osl/neighboring8.h"
#include "osl/moveOrder.h"
#include "osl/applyMoveWithPath.h"

#include "osl/hashEffectState.h"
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
      int alpha, beta, depth;
      eval_t ev;
      QSearchNextMove(int& r, QSearch *s, int a, int b, int d, eval_t e)
	: result(r), searcher(s), alpha(a), beta(b), depth(d), ev(e)
      {
      }
      void operator()(Position lastTo)
      {
	result = (*searcher).template search<PlayerTraits<P>::opponent>
	  (beta, alpha, depth-1, ev, lastTo);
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
      Piece exceptFor;
      QSearchGenerateWithCheck(const QSearch *s, MoveVector& o, Piece e)
	: searcher(s), out(o), exceptFor(e)
      {
      }
      void operator()(Piece targetPiece)
      {
	if (targetPiece != exceptFor)
	  (*searcher).template generateCaptureMoves<P>(targetPiece, out);
      }
    };
  } // namespace search
} // namespace osl

template <class State, class EvalT, class Checkmate>
template <osl::Player P, osl::Ptype PTYPE, bool checkExceptFor> 
inline
void osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
generateCaptureMoves(MoveVector& moves, Piece exceptFor) const
{
  if (checkExceptFor && isPiece(exceptFor) && (getPtype(exceptFor) == PTYPE))
  {
    typedef QSearchGenerateWithCheck<QuiescenceSearch,P> generator_t;
    generator_t generator(this, moves, exceptFor);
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
    (static_cast<const NumEffectState&>(state), getPosition(target), store);
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P, osl::Ptype PTYPE, bool hasRecord> 
inline
bool osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
examineCapture(QuiescenceRecord *record,
	       int& curVal, MoveVector& moves, int& alpha, int beta, 
	       int depth, eval_t ev, Piece lastMovePiece)
{
  if (! isRecorded<hasRecord,Ptype>(record, PTYPE))
  {
    moves.clear();
    if (hasRecord)
      // 合流があるとTakeBackがPATHにより違うため表に保存する手は全部作る
      generateCaptureMoves<P,PTYPE,false>(moves, lastMovePiece);
    else
      generateCaptureMoves<P,PTYPE,true>(moves, lastMovePiece);
    recordGeneration<hasRecord>(record, PTYPE, moves);
    // 取る駒の成，相手の利きのあるなしで sort すると速い?
    return examineMoves<P,true,hasRecord,hasRecord>
      (record, curVal, &*moves.begin(), &*moves.end(), alpha, beta, depth, ev,
       getPosition(lastMovePiece));
  }
  return false;
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P, bool allowCut, bool hasRecord, bool checkExceptFor> 
inline
bool osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
examineMoves(QuiescenceRecord *record, int& curVal, 
	     const Move *first, const Move *last, 
	     int& alpha, int beta, int depth, eval_t ev,
	     Position exceptFor)
{
  using namespace move_classifier;
  assert(EvalTraits<P>::notLessThan(alpha, curVal));
  while (first != last)
  {
    eval_t newEv = ev;
    const Move move = *first++;
    ApplyMoveOfTurn::doMove(newEv, state, move);

    const Position to = getTo(move);
    if (checkExceptFor && (to == exceptFor))
      continue;
    if (allowCut)
    {
      const Position from = getFrom(move);
      // この辺枝刈の基準が決まったら専用の手生成コードを書くと速そう
      const Ptype ptype = getPtype(move);
      // Check::isMember は 140 clockくらい 
      // 動かしてから判定するのとどちらが速いかは実験してから
      if (EvalTraits<P>::notLessThan(curVal, newEv.getVal())
 	  && (! Check<P>::isMember(state, ptype, from, to)))
 	continue;
#if 0
      // 損が確実な手を枝刈
      // 玉以外の素抜きも考えると危険
      const Player Opponent = PlayerTraits<P>::opponent; 	   
      const Position opKing = state.template getKingPosition<Opponent>();
      if (state.hasEffectBy(Opponent, to)
 	  && (ptypeEvalTable.getVal(getOldPtype(move))
 	      > ptypeEvalTable.getVal(getCapturePtype(move)))
 	  && (! state.hasEffectNotBy(P, state.
 				     getPieceOnBoard(getFrom(move)), to)))
 	continue;
#endif
      // 成
      if (ShouldPromoteCut::canIgnore<P>(ptype, to))
	continue;
    }
    
    int result;
    QSearchNextMove<QuiescenceSearch,P> 
      helper(result, this, alpha, beta, depth, newEv);
    ApplyMoveWithPath<P>::doUndoMove(state, path, move, helper);
    if (EvalTraits<P>::betterThan(result, curVal))
    {
      curVal = result;
      if (EvalTraits<P>::betterThan(result, alpha))
      {
	alpha = result;
	if (hasRecord)
	{
	  // 取り合いの結果詰なら本当に詰
	  if (base_t::isWinValue(P, curVal))
	    record->setLowerBound(SearchTable::CheckMateSpecialDepth, 
				  curVal, move);
	  else
	    record->setLowerBound(depth, curVal, move);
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
    inline QuiescenceRecord *qallocate(SimpleHashTable& table,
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
template <osl::Player P>
int osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
search(int alpha, int beta, int depth, eval_t ev, Position lastTo)
{
  assert((alpha % 2) ==0);
  assert((beta % 2) == 0);
  assert(EvalTraits<P>::notLessThan(beta, alpha));
  
  // 自殺手を手生成でフィルタすると遅くなる
  if (EffectUtil::isKingInCheck(alt(P), state))
    return base_t::winValue(P);

  const bool isKingInCheck = EffectUtil::isKingInCheck(P, state);
  // 王手でなければパスを認めるので最初に getVal() する
  int curVal = ev.getVal();
  if (! isKingInCheck)
  {
    if ((depth <= 0)
	|| (EvalTraits<P>::notLessThan(curVal, beta)))
      return curVal;
    alpha = EvalTraits<P>::max(alpha, curVal);
  }
  else
  {
    // 王手ではパスできない
    curVal = base_t::winValue(alt(P));
  }
  QuiescenceRecord *record = qallocate(table, state, depth-maxDepth);
  if (record)
    return searchMain<P,true>(record, isKingInCheck, curVal,
			      alpha, beta, depth, ev, lastTo);
  else
    return searchMain<P,false>(0, isKingInCheck, curVal,
			       alpha, beta, depth, ev, lastTo);
}

template <class State, class EvalT, class Checkmate>
template <bool hasRecord, class MOVE_TYPE> 
void osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
recordGeneration(QuiescenceRecord *record, MOVE_TYPE type, 
		 const MoveVector& moves)
{
  if (hasRecord)
  {
    assert(! record->flags.isGenerated(type));
    record->flags.recordGeneration(type);
    record->moves.reserve(moves.size());
    record->moves.insert(record->moves.end(), 
			 moves.begin(), moves.end());
  }
}

template <class State, class EvalT, class Checkmate>
template <osl::Player P, bool hasRecord>
int osl::search::QuiescenceSearch<State,EvalT,Checkmate>::
searchMain(QuiescenceRecord *record, bool isKingInCheck, int curVal,
	   int alpha, int beta, int depth, eval_t ev, Position lastTo)
{
#ifndef NDEBUG
  static stat::Ratio ratio("QSearch: cut");
#endif
  assert(isKingInCheck || (depth > 0));
  assert((! hasRecord) || record);
  if (hasRecord)
  {
    if (record->lowerDepth >= depth)
    {
      if (EvalTraits<P>::notLessThan(record->lowerBound, alpha))
      {
	alpha  = record->lowerBound;
	curVal = record->lowerBound;
	if (EvalTraits<P>::notLessThan(record->lowerBound, beta))
	{
#ifndef NDEBUG
	  ratio.add(true);
#endif
	  return record->lowerBound;
	}
      }
    }
    if (record->upperDepth >= depth)
    {
      if (EvalTraits<P>::notLessThan(beta, record->upperBound))
      {
	beta = record->upperBound;
	if (EvalTraits<P>::notLessThan(alpha, record->upperBound))
	{
#ifndef NDEBUG
	  ratio.add(true);
#endif
	  return record->upperBound;
	}
      }
    }
#ifndef NDEBUG
    ratio.add(false);
#endif
  }

  MoveVector moves;
  if (isKingInCheck)
  {
    // 王手がかかっている時はきちんと逃げる
    // 打歩詰はdrop の王手が無ければ気にしなくて良い
    if (isRecorded<hasRecord,QuiescenceFlags::Flags>
	(record, QuiescenceFlags::ESCAPE))
    {
      examineMoves<P,false,hasRecord,false>
	(record, curVal, 
	 &*(record->moves.begin()),&*(record->moves.end()),
	 alpha, beta, depth, ev);
    }
    else
    {
      move_action::Store store(moves);
      GenerateEscape<P>::generate(static_cast<const NumEffectState&>(state),
				  state.template getKingPiece<P>(), store);
      // GenerateEscape は玉で取る手が逃げる手より後回しになることがあるので
      MoveOrder::reorderCaptures(moves.begin(), moves.end());
      recordGeneration<hasRecord,QuiescenceFlags::Flags>
	(record, QuiescenceFlags::ESCAPE, moves);
      examineMoves<P,false,hasRecord,false>
	(record, curVal, &*moves.begin(), &*moves.end(),alpha, beta, depth, ev);
    }
    if (hasRecord && EvalTraits<P>::notLessThan(beta, curVal))
    {
      record->setUpperBound(depth, curVal);
    }
    return curVal;
  }

  // 反映済のはず
  assert(alpha == EvalTraits<P>::max(alpha, curVal));
  assert(! EvalTraits<P>::notLessThan(alpha, beta));

  if (hasRecord)
  {
    if (record->bestMove)
    {
      if (! state.template isAlmostValidMove<false>(record->bestMove))
	throw HashCollision();
      
      assert(moves.empty());
      moves.push_back(record->bestMove);
      if (examineMoves<P,true,true,false>
	  (record, curVal, &*moves.begin(), &*moves.end(),
	   alpha, beta, depth, ev))
	return curVal;
      moves.clear();
    }
    if (examineMoves<P,true,true,false>
	(record, curVal, 
	 &*(record->moves.begin()),&*(record->moves.end()),
	 alpha, beta, depth, ev))
      return curVal;
  }
  
  // TakeBack 優先
  assert(moves.empty());
  const Piece lastMovePiece = state.getPieceOnBoard(lastTo);
  generateCaptureMoves<P>(lastMovePiece, moves);
  if (examineMoves<P,true,hasRecord,false>
      (record, curVal, &*moves.begin(), &*moves.end(),alpha, beta, depth, ev))
    return curVal;

  // 後は取る手
  if (examineCapture<P,ROOK,hasRecord>
      (record, curVal, moves, alpha, beta, depth, ev, lastMovePiece))
    return curVal;
  if (examineCapture<P,BISHOP,hasRecord>
      (record, curVal, moves, alpha, beta, depth, ev, lastMovePiece))
    return curVal;
  if (examineCapture<P,GOLD,hasRecord>
      (record, curVal, moves, alpha, beta, depth, ev, lastMovePiece))
    return curVal;
  if (examineCapture<P,SILVER,hasRecord>
      (record, curVal, moves, alpha, beta, depth, ev, lastMovePiece))
    return curVal;
  if (examineCapture<P,KNIGHT,hasRecord>
      (record, curVal, moves, alpha, beta, depth, ev, lastMovePiece))
    return curVal;
  if (examineCapture<P,LANCE,hasRecord>
      (record, curVal, moves, alpha, beta, depth, ev, lastMovePiece))
    return curVal;
  if (examineCapture<P,PAWN,hasRecord>
      (record, curVal, moves, alpha, beta, depth, ev, lastMovePiece))
    return curVal;
  if (! isRecorded<hasRecord,QuiescenceFlags::Flags>
      (record, QuiescenceFlags::PROMOTE))
  {
    moves.clear();
    move_action::Store store(moves);
    move_generator::Promote<P,typename State::effect_state_t,move_action::Store>
      ::generateMoves(state, store);
    recordGeneration<hasRecord>(record, QuiescenceFlags::PROMOTE, moves);
    if (examineMoves<P,false,hasRecord,false>
	(record, curVal, &*moves.begin(), &*moves.end(), alpha, beta, depth, ev))
      return curVal;
  }
  // cut しなかった
  assert(EvalTraits<P>::notLessThan(beta, curVal));

  // しょうがないので詰将棋 (シミュレーションのみ) を呼ぶ
#ifndef DONT_USE_CHECKMATE
  {
    Move checkMateMove=MOVE_INVALID;
    const std::pair<bool,bool> winfoundPair
      = checkmateSearcher->template isWinningStateByOracle<P>
      (state, path, checkMateMove);
    if (winfoundPair.first)
    {
      const int result = base_t::winValue(P);
      assert(checkMateMove);
      assert(isValid(checkMateMove));
      if (! hasRecord)
      {
	record = qallocate(table, state, 0);
	if (record)
	  record->setLowerBound(SearchTable::CheckMateSpecialDepth, 
				result, checkMateMove);
      }
      return result;
    }
  }
#endif

  if (hasRecord)
    record->setUpperBound(depth, curVal);
  return curVal;
}


#endif /* _QUIESCENCESEARCH_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
