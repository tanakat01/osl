/* moveInfo.h
 */
#ifndef OSL_MOVE_PROBABILITY_MOVEINFO_H
#define OSL_MOVE_PROBABILITY_MOVEINFO_H

#include "osl/move.h"
namespace osl
{
  namespace move_probability
  {
    class StateInfo;
    struct MoveInfo
    {
      Move move;
      int see, plain_see;
      bool check, open_check;
      Player player;
      MoveInfo(const StateInfo&, Move);

      bool adhocAdjustSlider(const StateInfo&) const;
      bool adhocAdjustBishopFork(const StateInfo&) const;
      bool adhocAdjustBreakThreatmate(const StateInfo&) const;
      bool adhocAdjustAttackCheckmateDefender(const StateInfo&) const;
      bool adhocAdjustKeepCheckmateDefender(const StateInfo&) const;
    };
  }
}

#endif /* OSL_MOVE_PROBABILITY_MOVEINFO_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
