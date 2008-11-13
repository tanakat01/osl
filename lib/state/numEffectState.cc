/* numEffectState.cc
 */
#include "osl/state/numEffectState.h"
#include "osl/effect/numSimpleEffect.tcc"
#include "osl/apply_move/doUndoMoveLock.tcc"
#include <iostream>
namespace osl
{
  // explicit template instantiation
  template class effect::NumSimpleEffect<PawnMaskState>;

  template bool NumSimpleEffect<PawnMaskState>:: 
  hasEffectByWithRemove<BLACK>(Position, Position) const;
  template bool NumSimpleEffect<PawnMaskState>:: 
  hasEffectByWithRemove<WHITE>(Position, Position) const;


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
