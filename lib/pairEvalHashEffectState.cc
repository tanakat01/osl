/* pairEvalHashEffectState.cc
 */
#include "osl/evalHashEffectState.h"
#include "osl/eval.tcc"
#include "osl/piecePairEval.h"
#include "osl/piecePairEval.tcc"
#include "osl/hash.tcc"
#include "osl/numSimpleEffect.tcc"

namespace osl
{
  // explicit template instantiation
  template EvalState<HashEffectState,PiecePairEval>;

}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
