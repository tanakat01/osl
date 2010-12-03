#include "osl/move_classifier/check_.h"
#include "osl/state/simpleState.h"
namespace osl
{
  // explicit template instantiation
  template struct move_classifier::Check<BLACK>;
  template struct move_classifier::Check<WHITE>;
}
