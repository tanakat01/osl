#include "osl/trace.h"
OSL_TRACE;

/* pairEvalHashEffectState.cc
 */
#include "osl/evalHashEffectState.h"
#include "osl/eval.tcc"
#include "osl/piecePairEval.h"
#include "osl/hash.tcc"
#include "osl/numSimpleEffect.tcc"

namespace osl
{
  // explicit template instantiation
  template class EvalState<HashEffectState,PiecePairEval>;

}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
