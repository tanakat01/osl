/* doUndoMoveLock.h
 */
#ifndef _DO_UNDO_MOVE_LOCK_H
#define _DO_UNDO_MOVE_LOCK_H

#include "osl/position.h"
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/piece.h"
#include "osl/move.h"
#include "osl/bitSimpleState.h"
#include <cassert>
namespace osl
{
  class BitSimpleState;
  /**
   * exception safe な doUndoMove
   *
   * {
   *   DoUndoMoveLock<State> lock(state, move); // ここで doMove される
   *   ...
   *   適当なコード
   * } // scope の終わりで undoMove される
   *
   * とりあえず BitSimpleState 専用で作ってみる
   */
  class DoUndoMoveLock
  {
  private:
    void (DoUndoMoveLock::*undo_function)();
    BitSimpleState& state;
    Position from, to;
    Piece oldPieceFrom;
    Player turn;
    int movePieceNumber;
    /** drop の場合は初期化されない */
    Piece capturedPiece;
    /** drop の場合は初期化されない */
    int promoteMask;
    /** drop だけ初期化される */
    int moveNumIndex, moveNumLow;
    /** capture だけ初期化される */
    int capturedPieceNumber, capturedNumIndex, capturedNumMask;
  public:
    /** Move から作成 */
    DoUndoMoveLock(BitSimpleState& s, Move move);
    /** simple move */
    DoUndoMoveLock(BitSimpleState& s, 
		   Position f, Position t, 
		   bool isPromote)
      : state(s), from(f), to(t),
	turn(s.getTurn()), promoteMask( ::osl::promoteMask(isPromote))
    {
      doSimpleMove();
    }
    /** capture move */
    DoUndoMoveLock(BitSimpleState& s, 
		   Position f, Position t, Piece captured,
		   bool isPromote)
      : state(s), from(f), to(t), 
	turn(s.getTurn()), capturedPiece(captured),
	promoteMask( ::osl::promoteMask(isPromote))
    {
      doCaptureMove();
    }
    /** drop move */
    DoUndoMoveLock(BitSimpleState& s, 
		   Position t, Ptype ptype)
      : state(s), to(t), turn(s.getTurn())
    {
      doDropMove(ptype);
    }
    
    ~DoUndoMoveLock()
    {
      assert(undo_function);
      (this->*undo_function)();
    }
  private:
    inline void doDropMove(Ptype);
    void undoDropMoveWithPawn();
    void undoDropMove();
    inline void undoDropMoveEpilogue();
    
    inline void doSimpleMove();
    void undoSimpleMoveWithPawn();
    void undoSimpleMove();
    inline void undoSimpleMoveEpilogue();

    inline void doCaptureMove();
    void undoCaptureMove();
    void undoCaptureMovePawnPromote();
    void undoCaptureMovePawnCapture();
    void undoCaptureMovePawnCapturePawnPromote();
    inline void undoCaptureMoveEpilogue();

  };
} // namespace osl

inline
void osl::DoUndoMoveLock::doDropMove(Ptype ptype)
{
  moveNumIndex=ptypeTable.getIndex(ptype);
  const unsigned int piecesOnHisStand=
    state.getOffBoardMask(turn).getMask(moveNumIndex) & ptypeTable.getMaskLow(ptype);
  assert(piecesOnHisStand);
  moveNumLow=bsf(piecesOnHisStand);
  movePieceNumber = moveNumLow|(moveNumIndex<<5);

  oldPieceFrom = state.getPieceOf(movePieceNumber);
  Piece newPiece = oldPieceFrom;
  newPiece += to-OFFBOARD;

  state.setPieceOf(movePieceNumber,newPiece);
  state.setBoard(to,newPiece);
  state.getOffBoardMaskRef(turn).xorMask(moveNumIndex,1<<moveNumLow);

  if(ptype==PAWN){
    state.setPawn(turn,to);
    state.setTurn(alt(turn));
    undo_function = &DoUndoMoveLock::undoDropMoveWithPawn;
  }
  else{
    state.setTurn(alt(turn));
    undo_function = &DoUndoMoveLock::undoDropMove;
  }
}

inline
void osl::DoUndoMoveLock::doSimpleMove()
{
  oldPieceFrom = state.getPieceAt(from);
  Piece newPiece=promoteWithMask(oldPieceFrom,promoteMask);
  newPiece+=(to-from);
  movePieceNumber = getNum(oldPieceFrom);
  state.setPieceOf(movePieceNumber,newPiece);
  state.setBoard(to,newPiece);
  state.setBoard(from,PIECE_EMPTY);

  if(promoteMask!=0 && movePieceNumber < PtypeTraits<PAWN>::indexLimit) 
  {
    state.clearPawn(turn,from);
    state.setTurn(alt(turn));

    undo_function = &DoUndoMoveLock::undoSimpleMoveWithPawn;

  }
  else
  {
    state.setTurn(alt(turn));
    undo_function = &DoUndoMoveLock::undoSimpleMove;
  }
      
}

inline
void osl::DoUndoMoveLock::doCaptureMove()
{
  const Ptype capturePtype=getPtype(capturedPiece);
  capturedPieceNumber=getNum(capturedPiece);
  capturedNumIndex=numToIndex(capturedPieceNumber);
  capturedNumMask=numToMask(capturedPieceNumber);

  state.getOffBoardMaskRef(turn).xorMask(capturedNumIndex,capturedNumMask);
  oldPieceFrom=state.getPieceAt(from);

  Piece newPiece=promoteWithMask(oldPieceFrom,promoteMask);
  newPiece+=(to-from);

  movePieceNumber=getNum(oldPieceFrom);
  state.setPieceOf(movePieceNumber,newPiece);
  state.setPieceOf(capturedPieceNumber,captured(capturedPiece));
  state.setBoard(to,newPiece);
  state.setBoard(from,PIECE_EMPTY);

  const Player nextTurn = alt(turn);
  state.setTurn(nextTurn);
  if (capturePtype==PAWN)
  {
    state.clearPawn(nextTurn,to);
    if(promoteMask!=0 && movePieceNumber<PtypeTraits<PAWN>::indexLimit){
      state.clearPawn(turn,from);
      undo_function = &DoUndoMoveLock::undoCaptureMovePawnCapturePawnPromote;
      return;
    }
    undo_function = &DoUndoMoveLock::undoCaptureMovePawnCapture;
    return;
  }

  if (promoteMask!=0 && movePieceNumber<PtypeTraits<PAWN>::indexLimit)
  {
    state.clearPawn(turn,from);
    undo_function = &DoUndoMoveLock::undoCaptureMovePawnPromote;
    return;
  }

  undo_function = &DoUndoMoveLock::undoCaptureMove;
}


#endif /* _DO_UNDO_MOVE_LOCK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
