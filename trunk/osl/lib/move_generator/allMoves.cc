#include "osl/move_generator/allMoves.h"
#include "osl/move_generator/allMoves.tcc"
#include "osl/move_action/store.h"
#include "osl/numEffectState.h"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template struct AllMoves<NumEffectState, move_action::Store>;
    template void AllMoves<NumEffectState, move_action::Store>::generateMoves<BLACK>(const NumEffectState&,move_action::Store&);
    template void AllMoves<NumEffectState, move_action::Store>::generateMoves<WHITE>(const NumEffectState&,move_action::Store&);
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
