#ifndef _EVAL_TCC
#define _EVAL_TCC

#include "osl/eval.h"
#include "osl/applyMove.h"

namespace osl
{
  template<typename State,typename EvalT>
  EvalState<State,EvalT>::EvalState(State const& state) :State(state),ev(state){
  }
  template<typename State,typename EvalT>
  EvalState<State,EvalT>::~EvalState() {
  }

  template<typename State,typename EvalT>
  bool EvalState<State,EvalT>::isConsistent(bool showError) const{
    if(!State::isConsistent(showError)) return false;
    if(ev.getVal() != EvalT(*this).getVal()){
      if(showError) std::cerr << "eval missmatch " << ev.getVal() <<
		      " != " << EvalT(*this).getVal() << std::endl <<
		      *this << std::endl;
      return false;
    }
    return true;
  }

  struct GetValueAfterMove 
  {
    int *result;
    GetValueAfterMove(int *r) : result(r) {}
    template <class State>
    void operator()(State& state, Position)
    {
      *result = state.getVal();
    }
  };
  template<typename State,typename EvalT> inline
  int EvalState<State,EvalT>::computeValWithMoveWithoutSoma(Move move)
  {
    int val;
    ApplyMove::doUndoMove(*this, move, GetValueAfterMove(&val));
    return val;
  }

} // namespace osl

#endif /* _EVAL_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
