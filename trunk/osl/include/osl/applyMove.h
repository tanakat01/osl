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
  template <Player P,class State>
  struct ApplyDoUndoSimpleMove;
  template <Player P,class State>
  struct ApplyDoUndoCaptureMove;
  template <Player P,class State>
  struct ApplyDoUndoDropMove;

  /**
   * doUndoMove を呼ぶためのインターフェース
   * 
   * ApplyMove<BLACK>::doUndoMove(state, move, function);
   * のように使う。
   * 各State は ApplyDoUndoXXXMove<State> の特殊化版を実装する
   */  
  template<Player P>
  struct ApplyMove
  {
    template <class State, class Func>
    static void doUndoMove(State& state, Move move, Func &f)
    {
      assert(P == getPlayer(move));
      assert(move && isValid(move));
      Position from=getFrom(move);
      Position to=getTo(move);
      if (isOffBoard(from))
      {
	assert(state.getPieceAt(to) == PIECE_EMPTY);
	ApplyDoUndoDropMove<P,State>::template doUndoDropMove<Func>(state,to,getPtype(move),f);
      }
      else
      {
	assert(state.getPieceAt(from) != PIECE_EMPTY);
	Piece captured=state.getPieceAt(to);
	if (captured != PIECE_EMPTY)
	{
	  ApplyDoUndoCaptureMove<P,State>::template doUndoCaptureMove<Func>
	    (state,from,to,captured,getPromoteMask(move),f);
	}
	else
	{
	  ApplyDoUndoSimpleMove<P,State>::template doUndoSimpleMove<Func>
	    (state,from,to,getPromoteMask(move),f);
	}
      }
    }
  };

  /**
   * doUndoMove を呼ぶためのインターフェース
   * 
   * ApplyMoveOfTurn::doUndoMove(state, move, function);
   * のように使う。
   * ApplyMove と違って Player をtemplate 引数にする必要がない
   */  
  struct ApplyMoveOfTurn
  {
    template <class State, class Func>
    static void doUndoMove(State& state, Move move, Func &f)
    {
      assert(state.getTurn() == getPlayer(move));
      if (getPlayer(move) == BLACK)
	ApplyMove<BLACK>::doUndoMove(state, move, f);
      else
	ApplyMove<WHITE>::doUndoMove(state, move, f);
    }
  };
} // namespace osl


#endif /* _APPLY_MOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
