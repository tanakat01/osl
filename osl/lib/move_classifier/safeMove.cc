#include "osl/move_classifier/safeMove.h"
#include "osl/state/numEffectState.h"
namespace osl
{
  // explicit template instantiation
  template struct move_classifier::SafeMove<BLACK>;
  template struct move_classifier::SafeMove<WHITE>;
#ifdef NEED_EXTRA_TEMPLATE_INSTANTIATION
  template
  bool move_classifier::SafeMove<BLACK>::isMember(const NumEffectState& state, 
						  Ptype ptype,Position from,Position to);
  template
  bool move_classifier::SafeMove<WHITE>::isMember(const NumEffectState& state, 
						  Ptype ptype,Position from,Position to);
#endif
}
