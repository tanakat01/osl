#include "osl/trace.h"
OSL_TRACE;

/* evalHashEffectState.cc
 */
#include "osl/evalHashEffectState.h"
#include "osl/eval.tcc"
#include "osl/hash.tcc"
#include "osl/numSimpleEffect.tcc"
#include "osl/doUndoMoveLock.h"
#include "osl/doUndoMoveLock.tcc"

namespace osl
{
  // explicit template instantiation
  template class EvalState<HashEffectState,PieceEval>;
  template DoUndoMoveLock::DoUndoMoveLock(EvalState<HashEffectState,PieceEval>&,
					  Move);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
