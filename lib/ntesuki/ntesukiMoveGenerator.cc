/* ntesukiMoveGenerator.cc
 */
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/state/numEffectState.h"
#include <iostream>

osl::ntesuki::
GetAttackMoves::~GetAttackMoves()
{
  if (verbose)
  {
    std::cerr << "GetAttackMoves\t"
	      << reducedMovesCount << "/"
	      << allMovesCount << "\n";
  }
}

osl::ntesuki::
GetMultipleAttackMoves::~GetMultipleAttackMoves()
{
  if (verbose)
  {
    std::cerr << "GetMultipleAttackMoves\t"
	      << reducedMovesCount << "/"
	      << allMovesCount << "\n";
  }
}

osl::ntesuki::
GetLimitedAttackMoves::~GetLimitedAttackMoves()
{
  if (verbose)
  {
    std::cerr << "GetLimitedAttackMoves\t"
	      << reducedMovesCount << "/"
	      << allMovesCount << "\n";
  }
}

osl::ntesuki::
GetVeryLimitedAttackMoves::~GetVeryLimitedAttackMoves()
{
  if (verbose)
  {
    std::cerr << "GetVeryLimitedAttackMoves\t"
	      << reducedMovesCount << "/"
	      << allMovesCount << "\n";
  }
}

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
