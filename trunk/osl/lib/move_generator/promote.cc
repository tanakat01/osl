#include "osl/move_generator/promote.h"
#include "osl/move_generator/promote.tcc"
#include "osl/move_action/store.h"
#include "osl/numEffectState.h"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template struct Promote<BLACK,NumEffectState, move_action::Store,true>;
    template struct Promote<WHITE,NumEffectState, move_action::Store,true>;
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
