#include "osl/move_generator/addEffect.h"
#include "osl/move_generator/addEffect.tcc"
#include "osl/move_action/store.h"
#include "osl/numEffectState.h"

namespace osl{
  // explicit template instantiation
  template move_generator::AddEffect<NumEffectState, move_action::Store>;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
