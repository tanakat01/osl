/* simple.h
 */
#ifndef _STATE_H
#define _STATE_H
#include "osl/move.h"
#include "osl/piece.h"
namespace osl{
  template <class State>
  struct ApplyDoUndoSimpleMove;
  template <class State>
  struct ApplyDoUndoCaptureMove;
  template <class State>
  struct ApplyDoUndoDropMove;

  template<typename State>
  inline void doMoveFun(State & state,Move move){
    assert(state.isAlmostValidMove(move) ||
	   (std::cerr << state << move << std::endl,0)
	   );
    Position from=getFrom(move);
    Position to=getTo(move);
    if(from==OFFBOARD){
      state.doDropMove(to,getPtype(move));
    }
    else{
      Piece p1=state.getPieceAt(to);
      if(p1 != PIECE_EMPTY){
	state.doCaptureMove(from,to,p1,getPromoteMask(move));
      }
      else{
	state.doSimpleMove(from,to,getPromoteMask(move));
      }
    }
    state.setTurn(alt(state.getTurn()));
  }

  template<typename State>
  inline void undoMoveFun(State & state,Move move){
    state.setTurn(alt(state.getTurn()));
    Position from=getFrom(move);
    Position to=getTo(move);
    if(from==OFFBOARD){
      state.undoDropMove(to,getPtype(move));
    }
    else{
      Ptype capturePtype=getCapturePtype(move);
      if(capturePtype!=PTYPE_EMPTY){
	state.undoCaptureMove(from,to,capturePtype,getPromoteMask(move));
      }
      else{
	state.undoSimpleMove(from,to,getPromoteMask(move));
      }
    }
  }
  

  
}
#endif /* _STATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
