/* pairEvalHashEffectState.cc
 */
#include "osl/state/evalHashEffectState.h"
#include "osl/eval/evalState.tcc"
#include "osl/eval/piecePairEval.h"
#include "osl/hash/hashState.tcc"
#include "osl/effect/numSimpleEffect.tcc"

namespace osl
{
  // explicit template instantiation
  template class eval::EvalState<state::HashEffectState,eval::PiecePairEval>;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
