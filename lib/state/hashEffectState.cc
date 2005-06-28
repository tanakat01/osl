/* hashEffectState.cc
 */
#include "osl/state/hashEffectState.h"
#include "osl/hash/hashState.tcc"
#include "osl/effect/numSimpleEffect.tcc"
#include "osl/apply_move/doUndoMoveLock.h"
#include "osl/apply_move/doUndoMoveLock.tcc"

namespace osl
{
  // explicit template instantiation
  template class hash::HashState<NumEffectState>;
  template DoUndoMoveLock::DoUndoMoveLock(hash::HashState<NumEffectState>&,
					  Move);
#ifdef __APPLE__
  template class DoUndoMoveLockDrop<HashState<NumEffectState> >;
  template class DoUndoMoveLockCapture<HashState<NumEffectState> >;
  template class DoUndoMoveLockSimple<HashState<NumEffectState> >;
#endif
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
