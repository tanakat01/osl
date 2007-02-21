/* evalHashEffectState.cc
 */
#include "osl/state/evalHashEffectState.h"
#include "osl/eval/evalState.tcc"
#include "osl/hash/hashState.tcc"
#include "osl/effect/numSimpleEffect.tcc"
#include "osl/apply_move/doUndoMoveLock.h"
#include "osl/apply_move/doUndoMoveLock.tcc"

namespace osl
{
  // explicit template instantiation
  template class eval::EvalState<HashEffectState,PieceEval>;
  template apply_move::DoUndoMoveLock::
  DoUndoMoveLock(eval::EvalState<HashEffectState,PieceEval>&, Move);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
