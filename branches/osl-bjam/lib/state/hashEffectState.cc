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
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
