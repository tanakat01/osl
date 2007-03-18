#include "osl/move_generator/promote_.h"
#include "osl/move_generator/promote_.tcc"
#include "osl/move_action/store.h"
#include "osl/state/numEffectState.h"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template struct Promote<BLACK,NumEffectState, move_action::Store,true>;
    template struct Promote<WHITE,NumEffectState, move_action::Store,true>;
#ifdef NEED_EXTRA_TEMPLATE_INSTANTIATION
    template void osl::move_generator::Promote<(osl::Player)0, osl::NumSimpleEffect<osl::PawnMaskState>, osl::move_action::Store, true>::generateMovesPtype<(osl::Ptype)10>(osl::NumSimpleEffect<osl::PawnMaskState> const&, osl::move_action::Store&);
    template void osl::move_generator::Promote<(osl::Player)0, osl::NumSimpleEffect<osl::PawnMaskState>, osl::move_action::Store, true>::generateMovesPtype<(osl::Ptype)11>(osl::NumSimpleEffect<osl::PawnMaskState> const&, osl::move_action::Store&);
    template void osl::move_generator::Promote<(osl::Player)0, osl::NumSimpleEffect<osl::PawnMaskState>, osl::move_action::Store, true>::generateMovesPtype<(osl::Ptype)12>(osl::NumSimpleEffect<osl::PawnMaskState> const&, osl::move_action::Store&);
    template void osl::move_generator::Promote<(osl::Player)0, osl::NumSimpleEffect<osl::PawnMaskState>, osl::move_action::Store, true>::generateMovesPtype<(osl::Ptype)13>(osl::NumSimpleEffect<osl::PawnMaskState> const&, osl::move_action::Store&);
    template void osl::move_generator::Promote<(osl::Player)0, osl::NumSimpleEffect<osl::PawnMaskState>, osl::move_action::Store, true>::generateMovesPtype<(osl::Ptype)14>(osl::NumSimpleEffect<osl::PawnMaskState> const&, osl::move_action::Store&);
    template void osl::move_generator::Promote<(osl::Player)0, osl::NumSimpleEffect<osl::PawnMaskState>, osl::move_action::Store, true>::generateMovesPtype<(osl::Ptype)15>(osl::NumSimpleEffect<osl::PawnMaskState> const&, osl::move_action::Store&);

    template void osl::move_generator::Promote<(osl::Player)-1, osl::NumSimpleEffect<osl::PawnMaskState>, osl::move_action::Store, true>::generateMovesPtype<(osl::Ptype)10>(osl::NumSimpleEffect<osl::PawnMaskState> const&, osl::move_action::Store&);
    template void osl::move_generator::Promote<(osl::Player)-1, osl::NumSimpleEffect<osl::PawnMaskState>, osl::move_action::Store, true>::generateMovesPtype<(osl::Ptype)11>(osl::NumSimpleEffect<osl::PawnMaskState> const&, osl::move_action::Store&);
    template void osl::move_generator::Promote<(osl::Player)-1, osl::NumSimpleEffect<osl::PawnMaskState>, osl::move_action::Store, true>::generateMovesPtype<(osl::Ptype)12>(osl::NumSimpleEffect<osl::PawnMaskState> const&, osl::move_action::Store&);
    template void osl::move_generator::Promote<(osl::Player)-1, osl::NumSimpleEffect<osl::PawnMaskState>, osl::move_action::Store, true>::generateMovesPtype<(osl::Ptype)13>(osl::NumSimpleEffect<osl::PawnMaskState> const&, osl::move_action::Store&);
    template void osl::move_generator::Promote<(osl::Player)-1, osl::NumSimpleEffect<osl::PawnMaskState>, osl::move_action::Store, true>::generateMovesPtype<(osl::Ptype)14>(osl::NumSimpleEffect<osl::PawnMaskState> const&, osl::move_action::Store&);
    template void osl::move_generator::Promote<(osl::Player)-1, osl::NumSimpleEffect<osl::PawnMaskState>, osl::move_action::Store, true>::generateMovesPtype<(osl::Ptype)15>(osl::NumSimpleEffect<osl::PawnMaskState> const&, osl::move_action::Store&);
#endif
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
