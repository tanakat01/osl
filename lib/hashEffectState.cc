/* hashEffectState.cc
 */
#include "osl/hashEffectState.h"
#include "osl/numSimpleEffect.tcc"

namespace osl
{
  // explicit template instantiation
  template EffectState<BitSimpleState,NumSimpleEffectTable<BitSimpleState> >;
  template HashState<NumEffectState,HashKey>;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
