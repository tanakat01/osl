/* applyMove.h
 */
#ifndef _APPLY_MOVE_H
#define _APPLY_MOVE_H

#include "osl/position.h"
#include "osl/move.h"
#include "osl/piece.h"

namespace osl
{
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
   * 各State は ApplyDoUndoSimpleMove<State> (など)の特殊化版を実装すれば高速化できる。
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
      if(from==OFFBOARD){
	assert(state.getPieceAt(to) == PIECE_EMPTY);
	ApplyDoUndoDropMove<State>::template doUndoDropMove<Func>(state,to,getPtype(move),f);
      }
      else{
	assert(state.getPieceAt(from) != PIECE_EMPTY);
	Piece p1=state.getPieceAt(to);
	if(p1 != PIECE_EMPTY){
	  ApplyDoUndoCaptureMove<State>::template doUndoCaptureMove<Func>
	    (state,from,to,p1,getPromoteMask(move),f);
	}
	else{
	  ApplyDoUndoSimpleMove<State>::template doUndoSimpleMove<Func>
	    (state,from,to,getPromoteMask(move),f);
	}
      }
    }
  };

  // default implementations
  // 
  template <class State>
  struct ApplyDoUndoSimpleMove
  {
    /**
     * doMove と undoMove 相当の処理をState 型に関して処理を行う
     */
    template <typename F>
    static void doUndoSimpleMove(State& s, 
				 Position from, Position to, int promoteMask,F func)
    {
      s.doSimpleMove(from,to,promoteMask);
      s.setTurn(alt(s.getTurn()));
      func(to);
      s.setTurn(alt(s.getTurn()));
      s.undoSimpleMove(from,to,promoteMask);
    }
  };
  template <class State>
  struct ApplyDoUndoDropMove
  {
    template <typename F>
    static void doUndoDropMove(State& s, Position to, Ptype ptype,F func)
    {
      s.doDropMove(to,ptype);
      s.setTurn(alt(s.getTurn()));
      func(to);
      s.setTurn(alt(s.getTurn()));
      s.undoDropMove(to,ptype);
    }
  };
  template <class State>
  struct ApplyDoUndoCaptureMove
  {
    template <typename F>
    static void doUndoCaptureMove(State& s, Position from, Position to, Piece victim, 
				  int promoteMask, F func)
    {
      Ptype capturePtype=getPtype(victim);
      s.doCaptureMove(from,to,victim,promoteMask);
      s.setTurn(alt(s.getTurn()));
      func(to);
      s.setTurn(alt(s.getTurn()));
      s.undoCaptureMove(from,to,capturePtype,promoteMask);
    }
  };
}


#endif /* _APPLY_MOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
