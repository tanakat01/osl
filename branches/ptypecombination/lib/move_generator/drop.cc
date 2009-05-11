#include "osl/move_generator/drop.h"
#include "osl/move_generator/drop.tcc"
#include "osl/move_action/store.h"
#include "osl/state/numEffectState.h"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template struct Drop<move_action::Store>;
    template void Drop<move_action::Store>::generateMoves<BLACK>(const NumEffectState&,move_action::Store&);
    template void Drop<move_action::Store>::generateMoves<WHITE>(const NumEffectState&,move_action::Store&);
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
