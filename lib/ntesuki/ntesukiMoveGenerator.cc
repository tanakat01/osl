#include "osl/trace.h"
OSL_TRACE;

/* ntesukiMoveGenerator.cc
 */
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/numEffectState.h"

#if 0
namespace osl
{
  namespace ntesuki
  {
    template struct GetMultipleAttackMoves <NumEffectState>;
    template struct GetAttackMoves <NumEffectState>;
    template struct GetLimitedAttackMoves <NumEffectState>;
  }
}


template <>
unsigned int
osl::ntesuki::GetMultipleAttackMoves<osl::NumEffectState>::allMovesCount;

template <>
unsigned int
osl::ntesuki::GetMultipleAttackMoves<osl::NumEffectState>::reducedMovesCount;

template <>
unsigned int
osl::ntesuki::GetAttackMoves<osl::NumEffectState>::allMovesCount;

template <>
unsigned int
osl::ntesuki::GetAttackMoves<osl::NumEffectState>::reducedMovesCount;

template <>
unsigned int
osl::ntesuki::GetLimitedAttackMoves<osl::NumEffectState>::allMovesCount;

template <>
unsigned int
osl::ntesuki::GetLimitedAttackMoves<osl::NumEffectState>::reducedMovesCount;
#else
#endif
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
