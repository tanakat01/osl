/* checkMoveGenerator.cc
 */

#include "osl/checkmate/checkMoveGenerator.h"
#include "osl/checkmate/checkMoveGenerator.tcc"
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
