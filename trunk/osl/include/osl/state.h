/* simple.h
 */
#ifndef _STATE_H
#define _STATE_H
#include "osl/move.h"
#include "osl/piece.h"
#include "osl/player.h"

namespace osl
{
  template <Player P,class State>
  struct ApplyDoUndoSimpleMove;
  template <Player P,class State>
  struct ApplyDoUndoCaptureMove;
  template <Player P,class State>
  struct ApplyDoUndoDropMove;

  template<typename State>
  inline void doMoveFun(State & state,Move move){
    assert(state.isAlmostValidMove(move));
    Position from=getFrom(move);
    Position to=getTo(move);
    if(isOffBoard(from)){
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
    state.changeTurn();
  }

}
#endif /* _STATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
