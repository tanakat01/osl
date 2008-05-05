#include "osl/move_generator/allMoves.h"
#include "osl/move_generator/allMoves.tcc"

namespace osl
{
#ifdef NEED_EXTRA_TEMPLATE_INSTANTIATION
  template void move_generator::AllMoves<NumEffectState,move_action::Store>::generateMoves<BLACK>(const NumEffectState&,move_action::Store&);
  template void move_generator::AllMoves<NumEffectState,move_action::Store>::generateMoves<WHITE>(const NumEffectState&,move_action::Store&);
#endif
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
