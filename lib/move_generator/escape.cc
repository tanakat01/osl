#include "osl/trace.h"
OSL_TRACE;

#include "osl/move_generator/escape.h"
#include "osl/move_generator/escape.tcc"
#include "osl/move_generator/pieceOnBoard.tcc"
#if 0
#  include "osl/move_action/checkFilter.h"
#endif
#include "osl/numEffectState.h"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template struct Escape<BLACK,NumEffectState, move_action::Store>;
    template struct Escape<WHITE,NumEffectState, move_action::Store>;

    template void GenerateEscapeKing::generate(const NumEffectState&, MoveVector&);

#if 0
    // checkFilter
    typedef move_action::CheckFilter<BLACK,NumEffectState,move_action::Store> black_filter_t;
    template Escape<BLACK,NumEffectState, black_filter_t>;
    typedef move_action::CheckFilter<WHITE,NumEffectState,move_action::Store> white_filter_t;
    template Escape<WHITE,NumEffectState, white_filter_t>;
#endif
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
