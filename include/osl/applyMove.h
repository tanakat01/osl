/* applyMove.h
 */
#ifndef _APPLY_MOVE_H
#define _APPLY_MOVE_H

#include "osl/position.h"
#include "osl/move.h"
#include "osl/piece.h"

namespace osl
{
  // Implementations are provided for evrey States.
  // It is important not to provide default implementations,
  // so as to detect missing implementation in compilation error
  template <class State>
  struct ApplyDoUndoSimpleMove;
  template <class State>
  struct ApplyDoUndoCaptureMove;
  template <class State>
  struct ApplyDoUndoDropMove;

  /**
   * doUndoMove を呼ぶためのインターフェース
   * 
   * ApplyMove::doUndoMove(state, move, function);
   * のように使う。
   * 各State は ApplyDoUndoXXXMove<State> の特殊化版を実装する
   */  
  struct ApplyMove
  {
    template <class State, class Func>
    static void doUndoMove(State& state, Move move, Func f)
    {
      assert(state.getTurn() == getPlayer(move));
      assert(move && isValid(move));
      Position from=getFrom(move);
      Position to=getTo(move);
      if (from==OFFBOARD)
      {
	assert(state.getPieceAt(to) == PIECE_EMPTY);
	ApplyDoUndoDropMove<State>::template doUndoDropMove<Func>(state,to,getPtype(move),f);
      }
      else
      {
	assert(state.getPieceAt(from) != PIECE_EMPTY);
	Piece captured=state.getPieceAt(to);
	if (captured != PIECE_EMPTY)
	{
	  ApplyDoUndoCaptureMove<State>::template doUndoCaptureMove<Func>
	    (state,from,to,captured,getPromoteMask(move),f);
	}
	else
	{
	  ApplyDoUndoSimpleMove<State>::template doUndoSimpleMove<Func>
	    (state,from,to,getPromoteMask(move),f);
	}
      }
    }
  };

}


#endif /* _APPLY_MOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
