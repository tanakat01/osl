#ifndef _EVAL_TCC
#define _EVAL_TCC

#include "eval.h"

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
      if(showError) std::cout << "eval missmatch " << ev.getVal() <<
		      " != " << EvalT(*this).getVal() << std::endl <<
		      *this << std::endl;
      return false;
    }
    return true;
  }

} // namespace osl

#endif /* _EVAL_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
