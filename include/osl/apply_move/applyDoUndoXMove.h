/* applyDoUndoXMove.h
 */
#ifndef _APPLYDOUNDOXMOVE_H
#define _APPLYDOUNDOXMOVE_H
#include "osl/player.h"

namespace osl
{
  namespace apply_move
  {
  // Implementations are specific for every States.
  // It is important not to provide default implementations,
  // so as to detect missing implementation in compilation error
  template <Player P,class State>
  struct ApplyDoUndoSimpleMove;
  template <Player P,class State>
  struct ApplyDoUndoCaptureMove;
  template <Player P,class State>
  struct ApplyDoUndoDropMove;
  } // namespace apply_move
} // namespace osl
#endif /* _APPLYDOUNDOXMOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
