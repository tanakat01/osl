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
  template Escape<BLACK,SimpleBoard, move_action::Store>;
  template Escape<WHITE,SimpleBoard, move_action::Store>;

  // 将来的には SimpleBoard と BitSimpleState はどちらかでよい
  template Escape<BLACK,BitSimpleState, move_action::Store>;
  template Escape<WHITE,BitSimpleState, move_action::Store>;

  template Escape<BLACK,NumEffectState, move_action::Store>;
  template Escape<WHITE,NumEffectState, move_action::Store>;
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
