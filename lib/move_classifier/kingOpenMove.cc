#include "osl/move_classifier/kingOpenMove.h"
#include "osl/simpleState.h"
namespace osl{
  // explicit template instantiation
  template move_classifier::KingOpenMove<BLACK,SimpleState>;
  template move_classifier::KingOpenMove<WHITE,SimpleState>;
}
