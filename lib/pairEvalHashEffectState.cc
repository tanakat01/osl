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

  template
  int PiecePairEval::computeValWithMove<EvalState<HashEffectState,PiecePairEval>,BLACK>
  (EvalState<HashEffectState,PiecePairEval>& state,Move move) const;
  template
  int PiecePairEval::computeValWithMove<EvalState<HashEffectState,PiecePairEval>,WHITE>
  (EvalState<HashEffectState,PiecePairEval>& state,Move move) const;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
