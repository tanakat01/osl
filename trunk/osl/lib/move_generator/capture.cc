/* generateCaptureMoves.cc
 */
#include "osl/move_generator/capture.h"
#include "osl/move_generator/capture.tcc"
#include "osl/move_action/store.h"
#include "osl/moveVector.h"
#include "osl/numEffectState.h"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template Capture<NumEffectState, move_action::Store>;
    template Capture<SimpleBoard, move_action::Store>;
    template Capture<BitSimpleState, move_action::Store>;
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
