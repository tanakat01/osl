/* numEffectState.cc
 */
#include "osl/numEffectState.h"
#include "osl/numSimpleEffect.tcc"
#include "osl/doUndoMoveLock.tcc"
#include <iostream>
namespace osl
{
  // explicit template instantiation
  template NumSimpleEffect<BitSimpleState>;
  template DoUndoMoveLock::DoUndoMoveLock(NumSimpleEffect<BitSimpleState>&,
					  Move);

  template
  bool operator==(const NumSimpleEffect<BitSimpleState>& et1,
		  const NumSimpleEffect<BitSimpleState>& et2);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
