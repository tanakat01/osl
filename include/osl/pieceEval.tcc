/* pieceEval.tcc
 */
#ifndef _PIECEEVAL_TCC
#define _PIECEEVAL_TCC
#include "osl/ptype.h"
#include "osl/pieceEval.h"
#include "osl/pieceVector.h"
#include "osl/applyMove.h"
#include "osl/storePieceVector.h"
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


  template<class State,Player P>
  int PieceEval::computeValWithMove(const State& state,Move move) const
  {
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
	// moveの結果目的のマスの利きが変わるのを調節
	/** この部分は effectの種類によっては高速に求まるかもしれない */
	Offset offset=to-from;
	/** offsetからshortを求める */
	/** knight moveは0にしたいが，directionTableには対応するものはない */
	Offset shortOffset=directionTable.getShortOffsetNotKnight(offset);
	// knightの場合は変わらない
	if(shortOffset!=OFFSET_ZERO){
	  Piece p;
	  for(Position pos=from-shortOffset;isEmpty(p=state.getPieceAt(pos));pos-=shortOffset);
	  if(isOnBoardBy<P>(p)){
	    // 利きあり
	    int moveMask=ptypeTable.getMoveMask(getPtype(p));
	    Direction dir=directionTable.getLongDirection(shortOffset);
	    if((moveMask&dirToMask(dir))!=0){
	      myPieces.add(p);
	    }
	  }
	  else if(isOnBoardBy<PlayerTraits<P>::opponent>(p)){
	    // 利きあり
	    int moveMask=ptypeTable.getMoveMask(getPtype(p));
	    Direction dir=directionTable.getLongDirection(-shortOffset);
	    if((moveMask&dirToMask(dir))!=0){
	      opponentPieces.add(p);
	    }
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
  }

} // namespace osl

#endif /* _PIECEEVAL_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
