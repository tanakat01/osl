#include "osl/move_generator/addEffectWithoutEffect.h"
#include "osl/move_action/store.h"
#include "osl/simpleState.h"
#ifdef RELEASE
#include "osl/move_generator/open.tcc"
#endif
#include "osl/move_action/safeFilter.h"

namespace osl{
  namespace move_generator
  {
    // explicit template instantiation
    template AddEffectWithoutEffect<SimpleState, move_action::Store>;
    template AddEffectWithoutEffect<SimpleState, move_action::SafeFilter<BLACK,SimpleState,move_action::Store> >;
    template AddEffectWithoutEffect<SimpleState, move_action::SafeFilter<WHITE,SimpleState,move_action::Store> >;
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

