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

}
#endif /* _STATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
