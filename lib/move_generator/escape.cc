#include "osl/move_generator/escape.h"
#include "osl/move_generator/escape.tcc"
#include "osl/move_generator/pieceOnBoard.tcc"
#include "osl/move_action/store.h"
#include "osl/numEffectState.h"

namespace osl
{
  namespace move_generator
  {
  // explicit template instantiation
  template Escape<BLACK,SimpleState, move_action::Store>;
  template Escape<WHITE,SimpleState, move_action::Store>;

  // 将来的には SimpleState と PawnMaskState はどちらかでよい
  template Escape<BLACK,PawnMaskState, move_action::Store>;
  template Escape<WHITE,PawnMaskState, move_action::Store>;

  template Escape<BLACK,NumEffectState, move_action::Store>;
  template Escape<WHITE,NumEffectState, move_action::Store>;
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
