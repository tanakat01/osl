#include "osl/trace.h"
OSL_TRACE;

#include "osl/move_generator/drop.h"
#include "osl/move_generator/drop.tcc"
#include "osl/move_action/store.h"
#include "osl/pawnMaskState.h"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template struct Drop<PawnMaskState, move_action::Store>;
    template void Drop<PawnMaskState, move_action::Store>::generateMoves<BLACK>(const PawnMaskState&,move_action::Store&);
    template void Drop<PawnMaskState, move_action::Store>::generateMoves<WHITE>(const PawnMaskState&,move_action::Store&);
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
