#include "osl/trace.h"
OSL_TRACE;

#include "osl/move_classifier/canAttackInNMoves.h"
#include "canAttackInThreeMovesTable.h"

bool
osl::move_classifier::canAttackInThreeMoves (Player player,
					     Ptype ptype,
					     Position myPos,
					     Position opKingPos)
{
  return canAttackInThreeMovesTable
    [ptype]
    [positionForBlack(myPos, player)]
    [positionForBlack(opKingPos, player)];
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
