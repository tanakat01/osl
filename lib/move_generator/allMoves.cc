#include "osl/move_generator/allMoves.h"
#include "osl/move_generator/allMoves.tcc"
#include "osl/move_action/store.h"
#include "osl/pawnMaskState.h"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template struct AllMoves<PawnMaskState, move_action::Store>;
    template void AllMoves<PawnMaskState, move_action::Store>::generateMoves<BLACK>(const PawnMaskState&,move_action::Store&);
    template void AllMoves<PawnMaskState, move_action::Store>::generateMoves<WHITE>(const PawnMaskState&,move_action::Store&);
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
