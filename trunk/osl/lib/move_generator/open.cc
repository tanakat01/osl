#include "osl/move_generator/open.h"
#include "osl/move_generator/open.tcc"
#include "osl/move_generator/allMoves.tcc"
#include "osl/move_action/store.h"
#include "osl/simpleState.h"
#include "osl/boardBitEffect.h"

namespace osl{
  // explicit template instantiation
  template move_generator::Open<SimpleState, move_action::Store>;
}

template<class State,class Action>
void osl::move_generator::Open<State, Action>::
generateOpenAttack(Player pl,const State& state,Position from,Piece p,Action& action,Position to,Direction dir)
{
  if(pl==BLACK)
    generateOpenAttack<BLACK>(state,from,p,action,to,dir);
  else
    generateOpenAttack<WHITE>(state,from,p,action,to,dir);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
