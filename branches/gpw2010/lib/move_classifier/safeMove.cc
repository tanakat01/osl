#include "osl/move_classifier/safeMove.h"
#include "osl/state/numEffectState.h"
namespace osl
{
  // explicit template instantiation
  template struct move_classifier::SafeMove<BLACK>;
  template struct move_classifier::SafeMove<WHITE>;
}
