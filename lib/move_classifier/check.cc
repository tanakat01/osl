#include "osl/trace.h"
OSL_TRACE;

#include "osl/move_classifier/check.h"
#include "osl/simpleState.h"
namespace osl
{
  // explicit template instantiation
  template struct move_classifier::Check<BLACK>;
  template struct move_classifier::Check<WHITE>;
}
