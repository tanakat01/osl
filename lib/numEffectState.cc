#include "osl/trace.h"
OSL_TRACE;

/* numEffectState.cc
 */
#include "osl/numEffectState.h"
#include "osl/numSimpleEffect.tcc"
#include "osl/doUndoMoveLock.tcc"
#include <iostream>
namespace osl
{
  // explicit template instantiation
#ifdef __APPLE__
  template class NumSimpleEffectTable<SimpleState>;
#endif
  template class NumSimpleEffect<PawnMaskState>;
  template DoUndoMoveLock::DoUndoMoveLock(NumSimpleEffect<PawnMaskState>&,
					  Move);
  template
  bool operator==(const NumSimpleEffect<PawnMaskState>& et1,
		  const NumSimpleEffect<PawnMaskState>& et2);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
