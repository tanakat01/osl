#include "osl/move_generator/allMoves.h"
#include "osl/move_generator/allMoves.tcc"
#include "osl/move_action/store.h"
#include "osl/simpleState.h"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template AllMoves<SimpleState, move_action::Store>;
    template void AllMoves<SimpleState, move_action::Store>::generateMoves<BLACK>(const SimpleState&,move_action::Store&);
    template void AllMoves<SimpleState, move_action::Store>::generateMoves<WHITE>(const SimpleState&,move_action::Store&);
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
