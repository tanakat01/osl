/* numEffectState.cc
 */
#include "osl/state/numEffectState.h"
#include "osl/effect/numSimpleEffect.tcc"
#include "osl/apply_move/doUndoMoveLock.tcc"
#include <iostream>
namespace osl
{
  // explicit template instantiation
#ifdef __APPLE__
  template class NumSimpleEffectTable<SimpleState>;
#endif
  template class effect::NumSimpleEffect<PawnMaskState>;

  template apply_move::
  DoUndoMoveLock::DoUndoMoveLock(effect::NumSimpleEffect<PawnMaskState>&,Move);
  template
  bool effect::operator==(const NumSimpleEffect<PawnMaskState>& et1,
			  const NumSimpleEffect<PawnMaskState>& et2);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
