#include "osl/move_generator/addEffect.h"
#include "osl/move_action/store.h"
#include "osl/simpleState.h"
#ifdef RELEASE
#include "osl/move_generator/open.tcc"
#endif
#include "osl/move_action/safeFilter.h"

namespace osl{
  // explicit template instantiation
  template move_generator::AddEffect<SimpleState, move_action::Store>;
  namespace move_generator
  {
    template AddEffect<SimpleState, move_action::SafeFilter<BLACK,SimpleState,move_action::Store> >;
    template AddEffect<SimpleState, move_action::SafeFilter<WHITE,SimpleState,move_action::Store> >;
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
