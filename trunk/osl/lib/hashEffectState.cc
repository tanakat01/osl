/* hashEffectState.cc
 */
#include "osl/hashEffectState.h"
#include "osl/numSimpleEffect.tcc"

namespace osl
{
  // explicit template instantiation
  template EffectState<BitSimpleState,NumSimpleEffectTable<BitSimpleState> >;
  template HashState<NumEffectState,HashKey>;

  template
  bool operator==(const EffectState<BitSimpleState,NumSimpleEffectTable<BitSimpleState> >& et1,
		  const EffectState<BitSimpleState,NumSimpleEffectTable<BitSimpleState> >& et2);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
