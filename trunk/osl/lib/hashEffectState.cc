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
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
