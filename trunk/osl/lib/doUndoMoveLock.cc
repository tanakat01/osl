/* doUndoMoveLock.cc
 */
#include "osl/doUndoMoveLock.h"
#include "osl/bitSimpleState.h"

osl::
DoUndoMoveLock::DoUndoMoveLock(BitSimpleState& s, Move move)
  : undo_function(0), state(s), from(getFrom(move)), to(getTo(move)), 
    turn(state.getTurn())
{
  if(from==OFFBOARD)
  {
    const Ptype ptype = getPtype(move);
    doDropMove(ptype);
    return;
  }

  capturedPiece = state.getPieceAt(to);
  promoteMask = getPromoteMask(move);
  if(capturedPiece != PIECE_EMPTY)
  {
    doCaptureMove();
  }
  else
  {
    doSimpleMove();
  }
}

/* ------------------------------------------------------------------------- */
/* drop */
/* ------------------------------------------------------------------------- */

void osl::
DoUndoMoveLock::undoDropMoveWithPawn()
{
  state.setTurn(turn);
  state.clearPawn(turn,to);
  undoDropMoveEpilogue();
}
void osl::
DoUndoMoveLock::undoDropMove()
{
  state.setTurn(turn);
  undoDropMoveEpilogue();
}
void osl::
DoUndoMoveLock::undoDropMoveEpilogue()
{
  state.getOffBoardMaskRef(turn).xorMask(moveNumIndex,1<<moveNumLow);
  state.setBoard(to,PIECE_EMPTY);
  state.setPieceOf(movePieceNumber,oldPieceFrom);
}


/* ------------------------------------------------------------------------- */
/* simple */
/* ------------------------------------------------------------------------- */

void osl::
DoUndoMoveLock::undoSimpleMoveWithPawn()
{
  state.setTurn(turn);
  state.setPawn(turn,from);
  undoSimpleMoveEpilogue();
}
void osl::
DoUndoMoveLock::undoSimpleMove()
{
  state.setTurn(turn);
  undoSimpleMoveEpilogue();
}
void osl::
DoUndoMoveLock::undoSimpleMoveEpilogue()
{
  state.setPieceOf(movePieceNumber,oldPieceFrom);
  state.setBoard(from,oldPieceFrom);
  state.setBoard(to,PIECE_EMPTY);
}


/* ------------------------------------------------------------------------- */
/* capture */
/* ------------------------------------------------------------------------- */

void osl::
DoUndoMoveLock::undoCaptureMove()
{
  undoCaptureMoveEpilogue();
}

void osl::
DoUndoMoveLock::undoCaptureMovePawnPromote()
{
  state.setPawn(turn,from);
  undoCaptureMoveEpilogue();
}
    
void osl::
DoUndoMoveLock::undoCaptureMovePawnCapture()
{
  state.setPawn(alt(turn),to);
  undoCaptureMoveEpilogue();
}

void osl::
DoUndoMoveLock::undoCaptureMovePawnCapturePawnPromote()
{
  state.setPawn(turn,from);
  state.setPawn(alt(turn),to);
  undoCaptureMoveEpilogue();
}
    
void osl::
DoUndoMoveLock::undoCaptureMoveEpilogue()
{
  state.setTurn(turn);

  state.getOffBoardMaskRef(turn).xorMask(capturedNumIndex,capturedNumMask);

  state.setPieceOf(movePieceNumber,oldPieceFrom);
  state.setPieceOf(capturedPieceNumber,capturedPiece);
  state.setBoard(from,oldPieceFrom);
  state.setBoard(to,capturedPiece);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
