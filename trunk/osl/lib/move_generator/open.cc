#include "osl/move_generator/open.h"
#include "osl/move_generator/open.tcc"
#include "osl/move_generator/allMoves.tcc"
#include "osl/move_action/store.h"
#include "osl/bitSimpleState.h"
#include "osl/boardBitEffect.h"

namespace osl{
  // explicit template instantiation
  template move_generator::Open<SimpleBoard, move_action::Store>;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
