#include "osl/move_classifier/check.h"
#include "osl/simpleState.h"
namespace osl{
  // explicit template instantiation
  template move_classifier::Check<BLACK,SimpleState>;
  template move_classifier::Check<WHITE,SimpleState>;
}
