#include "osl/move_generator/open.h"
#include "osl/move_generator/open.tcc"
#include "osl/move_generator/allMoves.tcc"
#include "osl/move_action/store.h"
#include "osl/move_action/safeFilter.h"
#include "osl/simpleState.h"
#include "osl/boardBitEffect.h"
#include "osl/numEffectState.h"

namespace osl
{
  // explicit template instantiation
  template move_generator::Open<SimpleState, move_action::Store>;
  template move_generator::Open<SimpleState, move_action::SafeFilter<BLACK,NumEffectState,move_action::Store> >;
  template move_generator::Open<SimpleState, move_action::SafeFilter<WHITE,NumEffectState,move_action::Store> >;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
