/* compositEvalHashEffectState.cc
 */
#include "osl/compositEvalHashEffectState.h"
#include "osl/eval.tcc"
#include "osl/pieceEval.tcc"
#include "osl/piecePairEval.h"
#include "osl/piecePairEval.tcc"
#include "osl/hash.tcc"
#include "osl/numSimpleEffect.tcc"

namespace osl
{
  // 後で移動すること
  int CompositEval::pieceBias=8;

  // explicit template instantiation
  template EvalState<HashEffectState,CompositEval>;

  template
  int CompositEval::computeValWithMove<EvalState<HashEffectState,CompositEval>,BLACK>
  (EvalState<HashEffectState,CompositEval>& state,Move move) const;
  template
  int CompositEval::computeValWithMove<EvalState<HashEffectState,CompositEval>,WHITE>
  (EvalState<HashEffectState,CompositEval>& state,Move move) const;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
