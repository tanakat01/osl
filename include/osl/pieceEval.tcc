/* pieceEval.tcc
 */
#ifndef _PIECEEVAL_TCC
#define _PIECEEVAL_TCC
#include "osl/pieceEval.h"
#include "osl/sortedPieces.h"
#include "osl/applyMove.h"
#include "osl/soma.h"

namespace osl 
{

  template<class State>
  PieceEval::PieceEval(State const& state){
    int ret=0;
    for(int num=0;num<PIECE_SIZE;num++){
      if(state.getOffBoardMask(BLACK).isSet(num)){
	ret+=ptypeEvalTable.getVal(newPtypeO(BLACK,numTable.getPtype(num)));
      }
      else if(state.getOffBoardMask(WHITE).isSet(num)){
	ret+=ptypeEvalTable.getVal(newPtypeO(WHITE,numTable.getPtype(num)));
      }
      else{
	assert(state.isOnBoardNum(num));
	Piece p=state.getPieceOf(num);
	ret+=ptypeEvalTable.getVal(getPtypeO(p));
      }
    }
    val=ret;
  }

  /** PieceEval::computeValWithMove で doUndoMove を使うための補助クラス */
  template<class State, Player P>
  struct PieceEvalDoUndoMoveHelper
  {
    State& state;
    /** 評価値を格納する場所 */
    int *val;
    Move move;
    const PieceEval *evaluator;
    PieceEvalDoUndoMoveHelper(State& s, int *v, Move lastMove, const PieceEval *e)
      : state(s), val(v), move(lastMove), evaluator(e)
    {
    }
    /** move 後の *val の値を計算する。*/
    void operator()(Position to)
    {
      if (state.template kingCanBeCaptured<P>()) 
      {
	// 動いた結果王が取られたら負け
	*val = (*evaluator).template minusInfty<P>() + EvalTraits<P>::delta*2;
	return;
      }
      // SOMA
      SortedPieces myPieces,opponentPieces;
      int vals[40];
      *val = evaluator->getVal();

      Soma<P> soma(&myPieces, &opponentPieces, val, vals, move);
      /** 最大取り返し数 */
      int i = soma.computeSoma
	(static_cast<typename State::effect_state_t&>(state), to);
      for(int j=i-1;j>=0;j--){
	//
	*val=EvalTraits<P>::max(*val,vals[j*2+1]);
	*val=EvalTraits<PlayerTraits<P>::opponent>::max(*val,vals[j*2]);
      }
    }
  };

  template<class State,Player P>
  int PieceEval::computeValWithMove(State& state,Move move) const{
    Position to=getTo(move);
    const bool kingIsInCheck = state.template kingCanBeCaptured<P>();
    
    if ((! state.hasEffectBy(alt(P),to))
	&& (! kingIsInCheck)) {
      const int val = getVal()+diffWithMove(state, move);
      assert(isEvalValueConsistent(val));
      return val;
    }
    int val = getVal();
    typedef PieceEvalDoUndoMoveHelper<State,P> helper_t;
    ApplyMove::doUndoMove(state, move, 
			  helper_t(state, &val, move, this));
    assert(isEvalValueConsistent(val));
    return val;
  }

} // namespace osl

#endif /* _PIECEEVAL_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
