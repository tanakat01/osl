#include "osl/move_generator/allMoves.h"
#include "osl/move_generator/allMoves.tcc"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template struct AllMoves<NumEffectState, move_action::Store>;
  } // namespace move_generator

  template void GenerateAllMoves::
  generate(Player, const NumEffectState&,MoveVector&);
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
