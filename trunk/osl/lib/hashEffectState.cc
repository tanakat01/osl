#include "osl/trace.h"
OSL_TRACE;

/* hashEffectState.cc
 */
#include "osl/hashEffectState.h"
#include "osl/hash.tcc"
#include "osl/numSimpleEffect.tcc"
#include "osl/doUndoMoveLock.h"
#include "osl/doUndoMoveLock.tcc"

namespace osl
{
  // explicit template instantiation
  template class HashState<NumEffectState>;
  template DoUndoMoveLock::DoUndoMoveLock(HashState<NumEffectState>&,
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
