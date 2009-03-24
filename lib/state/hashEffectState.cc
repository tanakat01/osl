/* hashEffectState.cc
 */
#include "osl/state/hashEffectState.h"
#include "osl/hash/hashState.tcc"
#include "osl/state/numEffectState.tcc"

namespace osl
{
  // explicit template instantiation
  template class hash::HashState<NumEffectState>;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
