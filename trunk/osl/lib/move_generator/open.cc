#include "osl/move_generator/open.h"
#include "osl/move_generator/open.tcc"
#include "osl/move_generator/allMoves.tcc"
#include "osl/move_action/store.h"
#include "osl/simpleState.h"
#include "osl/boardBitEffect.h"

namespace osl
{
  // explicit template instantiation
  template move_generator::Open<SimpleState, move_action::Store>;
}

// Mac OS X の gcc で template instantiation がうまくいかない対策
template<class State,class Action>
template<osl::Player P>
void osl::move_generator::Open<State, Action>::
generateOpenAttack(const State& state,Position from,Piece p,Action& action,Position to,Direction dir)
{
  switch(dir){
  case UL: generateOpenAttack<P,UL>(state,from,p,action,to); break;
  case U: generateOpenAttack<P,U>(state,from,p,action,to); break;
  case UR: generateOpenAttack<P,UR>(state,from,p,action,to); break;
  case L: generateOpenAttack<P,L>(state,from,p,action,to); break;
  case R: generateOpenAttack<P,L>(state,from,p,action,to); break;
  case DL: generateOpenAttack<P,UR>(state,from,p,action,to); break;
  case D: generateOpenAttack<P,U>(state,from,p,action,to); break;
  case DR: generateOpenAttack<P,UL>(state,from,p,action,to); break;
  default: assert(0);
  }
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
