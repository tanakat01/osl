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
  struct TakeBackValue
  {
    /** effectTo に利きのある駒を全て集める */
    template <class State, Player P>
    static void findEffectPieces(const State& state, Position effectTo,
				 PieceVector& myPieces, 
				 PieceVector& opponentPieces)
    {
      StorePieceVector myPiecesStore(&myPieces), 
	opponentPiecesStore(&opponentPieces);
      state.template forEachEffect<P,StorePieceVector>
	(effectTo, myPiecesStore);
      state.template forEachEffect<PlayerTraits<P>::opponent,StorePieceVector>
	(effectTo, opponentPiecesStore);
    }
    /** move 後に getTo(move) に利きのある駒を全て集める */
    template <class State, Player P>
    static void findEffectPiecesAfterMove(const State& state, Move move, 
					  PieceVector& myPieces, 
					  PieceVector& opponentPieces)
    {
      const Position from=getFrom(move);
      const Position to=getTo(move);
      const Player Opponent = PlayerTraits<P>::opponent;
      {
	// moveの結果目的のマスの利きが変わるのを調節
	/** この部分は effectの種類によっては高速に求まるかもしれない */
	Offset offset=to-from;
	/** offsetからshortを求める */
	/** knight moveは0にしたいが，directionTableには対応するものはない */
	Offset shortOffset=directionTable.getShortOffsetNotKnight(offset);
	// knightの場合は変わらない
	if (shortOffset!=OFFSET_ZERO){
	  Piece p;
	  for (Position pos=from-shortOffset;isEmpty(p=state.getPieceAt(pos));
	       pos-=shortOffset)
	    ;
	  if (isOnBoardBy<P>(p)){
	    // 利きあり
	    int moveMask=ptypeTable.getMoveMask(getPtype(p));
	    const Offset blackOffset = shortOffset*playerToMul(P);
	    Direction dir=directionTable.getLongDirection(blackOffset);
	    if ((moveMask&dirToMask(dir))!=0){
	      myPieces.push_back(p);
	    }
	  }
	  else if (isOnBoardBy<Opponent>(p)){
	    // 利きあり
	    int moveMask=ptypeTable.getMoveMask(getPtype(p));
	    const Offset blackOffset = -shortOffset*playerToMul(P);
	    Direction dir=directionTable.getLongDirection(blackOffset);
	    if ((moveMask&dirToMask(dir))!=0){
	      opponentPieces.push_back(p);
	    }
	  }
	}
      }
      StorePieceVector myPiecesStore(&myPieces), 
	opponentPiecesStore(&opponentPieces);
      Piece movePiece=state.getPieceAt(from);
      state.template forEachEffectNotBy<P,StorePieceVector>
	(to, movePiece,myPiecesStore);
      state.template forEachEffect<PlayerTraits<P>::opponent,StorePieceVector>
	(to, opponentPiecesStore);
    }
    
    /**
     * PieceVector をもとに取り返し値を計算する
     * 
     * @param P alt(P) からの取り返し
     * @param target ここに関する取り返し
     * @param ptypeo target にあると想定される駒
     */
    template <Player P>
    static int computeValue(Position target, PtypeO ptypeO, 
			    const PieceVector& myPieces, 
			    const PieceVector& opponentPieces)
    {
      int val = 0;
      int vals[PIECE_SIZE];
      const Player Opponent = PlayerTraits<P>::opponent;
      size_t i;
      for (i=0;i<opponentPieces.size();i++)
      {
	vals[i*2]=val;
	// opponentMove
	val+=ptypeEvalTable.getCaptureVal(ptypeO);
	Piece oppPiece=(opponentPieces)[i];
	ptypeO=getPtypeO(oppPiece);
	if (canPromote(ptypeO) 
	    && (canPromotePosition<Opponent>(target) 
		|| canPromotePosition<Opponent>(getPosition(oppPiece))))
	{
	  ptypeO=promote(ptypeO);
	  val+=ptypeEvalTable.getPromoteVal(ptypeO);
	}
	/**
	 * 相手の利きを伸ばすべき
	 */
	vals[i*2+1]=val;
	// myMove
	if (i>=myPieces.size()){
	  break;
	}
	val+=ptypeEvalTable.getCaptureVal(ptypeO);
	Piece myPiece=(myPieces)[i];
	ptypeO=getPtypeO(myPiece);
	if (canPromote(ptypeO) 
	    && (canPromotePosition<P>(target) 
		|| canPromotePosition<P>(getPosition(myPiece))))
	{
	  ptypeO=promote(ptypeO);
	  val+=ptypeEvalTable.getPromoteVal(ptypeO);
	}
      }
      for (int j=i-1;j>=0;j--)
      {
	val=EvalTraits<P>::max(val,vals[j*2+1]);
	val=EvalTraits<Opponent>::max(val,vals[j*2]);
      }
      return val;
    }
  };

  template<class State,Player P>
  int PieceEval::computeDiffAfterTakeBack(const State& state, Position focus)
  {
    const Piece target = state.getPieceOnBoard(focus);
    assert(isPiece(target));
    assert(P == getOwner(target));

    PieceVector myPieces,opponentPieces;
    TakeBackValue::findEffectPieces<State,P>(state, focus, 
					     myPieces, opponentPieces);
    myPieces.sort();
    opponentPieces.sort();

    return TakeBackValue::computeValue<P>(focus, getPtypeO(target), 
					  myPieces, opponentPieces);
  }

  template<class State,Player P>
  int PieceEval::computeDiffAfterMove(const State& state,Move move)
  {
    /** getTo(move) に利きのある駒を集める */
    PieceVector myPieces,opponentPieces;
    /**
     * moveの結果, 延びる効きがあるか
     */ 
    const Position from=getFrom(move);
    const Position to=getTo(move);
    int val=0; 
    /**
     * 現状で自分を除くすべての駒
     */
    if (isOffBoard(from)) // drop moveは簡単
    {
      TakeBackValue::findEffectPieces<State,P>(state, to, 
					       myPieces, opponentPieces);
    }
    else
    {
      val+=diffWithMove(state,move);
      TakeBackValue::
	findEffectPiecesAfterMove<State,P>(state, move, myPieces, opponentPieces);
    }
    /** pieceVectorに対するsortをする */
    myPieces.sort();
    opponentPieces.sort();

    return val + TakeBackValue::
      computeValue<P>(to,getPtypeO(move), myPieces, opponentPieces);
  }

} // namespace osl

#endif /* _PIECEEVAL_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
