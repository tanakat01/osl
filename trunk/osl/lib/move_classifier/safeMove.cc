#include "osl/move_classifier/safeMove.h"
#include "osl/simpleState.h"
namespace osl{
  // explicit template instantiation
  template move_classifier::SafeMove<BLACK,SimpleState>;
  template move_classifier::SafeMove<WHITE,SimpleState>;
}
