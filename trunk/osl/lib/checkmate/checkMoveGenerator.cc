/* checkMoveGenerator.cc
 */

#include "osl/checkmate/checkMoveGenerator.h"
#include "osl/checkmate/checkMoveGenerator.tcc"
#if 0
#include "osl/move_generator/escape.tcc"
#include "osl/move_generator/addEffect.tcc"
#include "osl/move_generator/capture.tcc"
#include "osl/move_generator/open.tcc"
#endif
#include "osl/hashEffectState.h"

namespace osl
{
  // explicit template instantiation
  template checkmate::CheckMoveGenerator<BLACK>;
  template checkmate::CheckMoveGenerator<WHITE>;
  
  template void checkmate::CheckMoveGenerator<BLACK>::generateEscape(
    const HashEffectState&, CheckMoveList&, Move);
  template void checkmate::CheckMoveGenerator<WHITE>::generateEscape(
    const HashEffectState&, CheckMoveList&, Move);

  template void checkmate::CheckMoveGenerator<BLACK>::generateAttack(
    const HashEffectState&, CheckMoveList&, Move);
  template void checkmate::CheckMoveGenerator<WHITE>::generateAttack(
    const HashEffectState&, CheckMoveList&, Move);
} // namespace osl

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
