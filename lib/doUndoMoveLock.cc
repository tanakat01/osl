/* doUndoMoveLock.cc
 */
#include "osl/doUndoMoveLock.h"
#include "osl/bitSimpleState.h"

osl::
DoUndoMoveLock::DoUndoMoveLock(BitSimpleState& s, Move move)
  : undo_function(0), state(s), from(getFrom(move)), to(getTo(move)), turn(state.getTurn())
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
