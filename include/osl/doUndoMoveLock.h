/* doUndoMoveLock.h
 */
#ifndef _DO_UNDO_MOVE_LOCK_H
#define _DO_UNDO_MOVE_LOCK_H

#include "osl/position.h"
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/piece.h"
#include "osl/move.h"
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
  struct DoUndoMoveLock
  {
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

    DoUndoMoveLock(BitSimpleState& s, Move move);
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

#endif /* _DO_UNDO_MOVE_LOCK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
