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
  struct ApplyDoUndoPutMove;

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
      Position from=getFrom(move);
      Position to=getTo(move);
      if(from==OFFBOARD){
	ApplyDoUndoPutMove<State>::template doUndoPutMove<Func>(state,to,getPtype(move),f);
      }
      else{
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
    template <typename F>
    static void doUndoSimpleMove(State& s, Position from, Position to, int promoteMask,F func){
      s.doSimpleMove(from,to,promoteMask);
      s.setTurn(alt(s.getTurn()));
      func(s,to);
      s.setTurn(alt(s.getTurn()));
      s.undoSimpleMove(from,to,promoteMask);
    }
  };
  template <class State>
  struct ApplyDoUndoPutMove
  {
    template <typename F>
    static void doUndoPutMove(State& s, Position to, Ptype ptype,F func){
      s.doPutMove(to,ptype);
      s.setTurn(alt(s.getTurn()));
      func(s,to);
      s.setTurn(alt(s.getTurn()));
      s.undoPutMove(to,ptype);
    }
  };
  template <class State>
  struct ApplyDoUndoCaptureMove
  {
    template <typename F>
    static void doUndoCaptureMove(State& s, Position from, Position to, Piece victim, 
				  int promoteMask, F func){
      Ptype capturePtype=getPtype(p1);
      s.doCaptureMove(from,to,p1,promoteMask);
      s.setTurn(alt(s.getTurn()));
      func(s,to);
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
