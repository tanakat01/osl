#include "osl/move_generator/escape_.h"
#include "osl/move_generator/escape_.tcc"
#include "osl/move_generator/pieceOnBoard.tcc"
#if 0
#  include "osl/move_action/checkFilter.h"
#endif
#ifdef NDEBUG
# include "osl/move_generator/capture_.tcc"
#endif
#include "osl/state/numEffectState.h"

namespace osl
{
  // explicit template instantiation
  template void GenerateEscapeKing::generate(const NumEffectState&, MoveVector&);
  namespace move_generator
  {
    template struct Escape<BLACK,NumEffectState, move_action::Store>;
    template struct Escape<WHITE,NumEffectState, move_action::Store>;
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
