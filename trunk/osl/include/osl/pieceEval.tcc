/* pieceEval.tcc
 */
#ifndef _PIECEEVAL_TCC
#define _PIECEEVAL_TCC
#include "osl/ptype.h"
#include "osl/pieceEval.h"
#include "osl/pieceVector.h"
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

#if 0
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
      PieceVector myPieces,opponentPieces;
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
#endif

  template<class State,Player P>
  int PieceEval::computeValWithMove(State& state,Move move) const{
#if 0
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
#else
    PieceVector myPieces,opponentPieces;
    /**
     * moveの結果, 延びる効きがあるか
     */ 
    Position from=getFrom(move);
    int val=getVal(); 
    Position to=getTo(move);
    /**
     * 現状で自分を除くすべての駒
     */
    StorePieceVector myPiecesStore(&myPieces), opponentPiecesStore(&opponentPieces);
    if(from==OFFBOARD){ // drop moveは簡単
      state.template forEachEffect<P,StorePieceVector>
	(to, myPiecesStore);
      state.template forEachEffect<PlayerTraits<P>::opponent,StorePieceVector>
	(to, opponentPiecesStore);
    }
    else{
      val+=diffWithMove(state,move);
      {
	/** この部分は effectの種類によっては高速に求まるかもしれない */
	Offset offset=to-from;
	/** offsetからshortを求める */
	/** knight moveは0にしたいが，directionTableには対応するものはない */
	Offset shortOffset=directionTable.getShortOffsetNotKnight(offset);
	/** knight move */
	if(shortOffset==OFFSET_ZERO) return val;
	Piece p;
	for(Position pos=from-shortOffset;isEmpty(p=state.getPieceAt(pos));pos-=shortOffset);
	if(onBoardBy<P>(p)){
	  // 利きあり
	  int moveMask=ptypeTable.getMoveMask(getPtype(p));
	  Direction dir=directionTable.getLongDirection(shortOffset);
	  if((moveMask&dirToMask(dir))!=0){
	    myPieces.add(p);
	  }
	}
	else if(onBoardBy<PlayerTraits<P>::opponent>(p)){
	  // 利きあり
	  int moveMask=ptypeTable.getMoveMask(getPtype(p));
	  Direction dir=directionTable.getLongDirection(-shortOffset);
	  if((moveMask&dirToMask(dir))!=0){
	    opponentPieces.add(p);
	  }
	}
      }
      Piece movePiece=state.getPieceAt(from);
      state.template forEachEffectNotBy<P,StorePieceVector>
	(to, movePiece,myPiecesStore);
      state.template forEachEffect<PlayerTraits<P>::opponent,StorePieceVector>
	(to, opponentPiecesStore);
    }
    /** pieceVectorに対するsortをする */
    myPieces.sort();
    opponentPieces.sort();
#if 0
    std::cerr << "myPieces=" << myPieces << std::endl;
    std::cerr << "opponentPieces=" << opponentPieces << std::endl;
#endif
    int vals[PIECE_SIZE];
    PtypeO ptypeO=getPtypeO(move);
    size_t i;
    for(i=0;i<opponentPieces.size();i++){
      vals[i*2]=val;
      // opponentMove
      val+=ptypeEvalTable.getCaptureVal(ptypeO);
      Piece oppPiece=(opponentPieces)[i];
      ptypeO=getPtypeO(oppPiece);
      if(canPromote(ptypeO) &&
	 (canPromotePosition<PlayerTraits<P>::opponent>(to) ||
	  canPromotePosition<PlayerTraits<P>::opponent>(getPosition(oppPiece)))){
	ptypeO=promote(ptypeO);
	val+=ptypeEvalTable.getPromoteVal(ptypeO);
      }
      /**
       * 相手の利きを伸ばすべき
       */
      vals[i*2+1]=val;
      // myMove
      if(i>=myPieces.size()){
	break;
      }
      val+=ptypeEvalTable.getCaptureVal(ptypeO);
      Piece myPiece=(myPieces)[i];
      ptypeO=getPtypeO(myPiece);
      if(canPromote(ptypeO) &&
	 (canPromotePosition<P>(to) ||
	  canPromotePosition<P>(getPosition(myPiece)))){
	ptypeO=promote(ptypeO);
	val+=ptypeEvalTable.getPromoteVal(ptypeO);
      }
    }
    for(int j=i-1;j>=0;j--){
      //
      val=EvalTraits<P>::max(val,vals[j*2+1]);
      val=EvalTraits<PlayerTraits<P>::opponent>::max(val,vals[j*2]);
    }
    return val;
#endif
  }

} // namespace osl

#endif /* _PIECEEVAL_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
