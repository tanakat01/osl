#include "osl/trace.h"
OSL_TRACE;

#include "osl/move_generator/allMoves.h"
#include "osl/move_generator/allMoves.tcc"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template struct AllMoves<NumEffectState, move_action::Store>;
#ifdef __APPLE__
    template void AllMoves<NumEffectState, move_action::Store>::
    generateMoves(Player p, const NumEffectState& state, move_action::Store& action);
    template void AllMoves<NumEffectState, move_action::Store>::
    generateMoves<BLACK>(const NumEffectState& state, move_action::Store& action);
    template void AllMoves<NumEffectState, move_action::Store>::
    generateMoves<WHITE>(const NumEffectState& state, move_action::Store& action);
#endif
  } // namespace move_generator

  template void GenerateAllMoves::
  generate(Player, const NumEffectState&,MoveVector&);
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
