#include "osl/trace.h"
OSL_TRACE;

/* compositEvalHashEffectState.cc
 */
#include "osl/compositEvalHashEffectState.h"
#include "osl/eval.tcc"
#include "osl/piecePairEval.h"
#include "osl/hash.tcc"
#include "osl/numSimpleEffect.tcc"
#include "osl/doUndoMoveLock.h"
#include "osl/doUndoMoveLock.tcc"

namespace osl
{
  // 後で移動すること
  const int CompositEval::pieceBias;
  const int CompositEval::progressMax;

  // explicit template instantiation
  template class EvalState<HashEffectState,CompositEval>;
  template DoUndoMoveLock::DoUndoMoveLock(EvalState<HashEffectState,CompositEval>&, Move);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
