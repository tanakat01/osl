#include "osl/move_generator/addEffect.h"
#include "osl/move_generator/addEffect.tcc"
#include "osl/move_action/store.h"
#include "osl/numEffectState.h"

namespace osl
{
  // explicit template instantiation
  template move_generator::AddEffect<NumEffectState, move_action::Store>;
}

template<class State,class Action>
void osl::move_generator::AddEffect<State,Action>::
generateMoves(Player p, const State& state, Position pos, Action& action)
{
  if(p==BLACK)
    generateMoves<BLACK>(state,pos,action);
  else
    generateMoves<WHITE>(state,pos,action);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
