/* pieceEval.h
 */
#ifndef _PIECEEVAL_TCC
#define _PIECEEVAL_TCC
#include "osl/pieceEval.h"
#include "osl/sortedPieces.h"
#include "osl/applyMove.h"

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
  template <Player P>
  struct PieceEvalDoUndoMoveHelper
  {
    /** 評価値を格納する場所 */
    int *val;
    Move move;
    const PieceEval *evaluator;
    PieceEvalDoUndoMoveHelper(int *v, Move lastMove, const PieceEval *e)
      : val(v), move(lastMove), evaluator(e)
    {
    }
    /** move 後の *val の値を調整する。
     *王がとられる場合意外は，*val の初期値に差分を加える
     */
    template<class State>
    void operator()(State& state, Position to)
    {
      if (state.template kingCanBeCaptured<P>()) 
      {
	// 動いた結果王が取られたら負け
	*val = (*evaluator).template minusInfty<P>() + EvalTraits<P>::delta*2;
	return;
      }
      // SOMA
      *val = evaluator->getVal();

      SortedPieces<State> myPieces,opponentPieces;
      state.template forSortedEffect<State,P,SortedPieces<State> >(to, myPieces);
      state.template forSortedEffect<State,PlayerTraits<P>::opponent,SortedPieces<State> >(to, opponentPieces);
      int vals[40];
      PtypeO ptypeO=getPtypeO(move);
      size_t i;
      for(i=0;i<opponentPieces.size();i++){
	vals[i*2]=*val;
	// opponentMove
	*val+=ptypeEvalTable.getCaptureVal(ptypeO);
	Piece oppPiece=opponentPieces[i];
	ptypeO=getPtypeO(oppPiece);
	if(canPromote(ptypeO) &&
	   (canPromotePosition<PlayerTraits<P>::opponent>(to) ||
	    canPromotePosition<PlayerTraits<P>::opponent>(getPosition(oppPiece)))){
	  ptypeO=promote(ptypeO);
	  *val+=ptypeEvalTable.getPromoteVal(ptypeO);
	}
	vals[i*2+1]=*val;
	// myMove
	if(i>=myPieces.size()){
	  break;
	}
	*val+=ptypeEvalTable.getCaptureVal(ptypeO);
	Piece myPiece=myPieces[i];
	ptypeO=getPtypeO(myPiece);
	if(canPromote(ptypeO) &&
	   (canPromotePosition<P>(to) ||
	    canPromotePosition<P>(getPosition(myPiece)))){
	  ptypeO=promote(ptypeO);
	  *val+=ptypeEvalTable.getPromoteVal(ptypeO);
	}
      }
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
      const int val = getVal()+diffWithMove(move);
      assert(isEvalValueConsistent(val));
      return val;
    }
    int val = getVal();
    ApplyMove::doUndoMove(state, move, 
			  PieceEvalDoUndoMoveHelper<P>(&val, move, this));
    assert(isEvalValueConsistent(val));
    return val;
  }

} // namespace osl

#endif /* _PIECEEVAL_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
