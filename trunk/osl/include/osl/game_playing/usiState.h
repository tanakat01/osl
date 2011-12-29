/* usiState.h
 */
#ifndef OSL_USISTATE_H
#define OSL_USISTATE_H
#include "osl/state/numEffectState.h"
#include "osl/stl/vector.h"

namespace osl
{
  namespace game_playing
  {
    struct UsiState
    {
      SimpleState initial_state;
      vector<Move> moves;
      volatile bool aborted;

      UsiState();
      ~UsiState();

      bool isSuccessorOf(const UsiState& parent);
      const NumEffectState currentState() const;
    };
  }
  using game_playing::UsiState;
}


#endif /* OSL_USISTATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
