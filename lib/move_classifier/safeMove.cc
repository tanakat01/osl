#include "osl/move_classifier/safeMove.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/state/numEffectState.h"

bool osl::move_classifier::isSafeMove(const NumEffectState& state, Move move)
{
    return ConditionAdaptor<SafeMove>::isMember(state, move);
}
namespace osl
{
  // explicit template instantiation
  template struct move_classifier::SafeMove<BLACK>;
  template struct move_classifier::SafeMove<WHITE>;
}
