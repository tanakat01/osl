/* ntesukiMoveGenerator.cc
 */
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/numEffectState.h"

namespace osl
{
  namespace ntesuki
  {
    template struct GetAttackMoves <NumEffectState>;
  }
}

template <>
unsigned int
osl::ntesuki::GetAttackMoves<osl::NumEffectState>::allMovesCount;

template <>
unsigned int
osl::ntesuki::GetAttackMoves<osl::NumEffectState>::reducedMovesCount;

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
