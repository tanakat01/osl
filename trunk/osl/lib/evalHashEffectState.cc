/* evalHashEffectState.cc
 */
#include "osl/evalHashEffectState.h"
#include "osl/eval.tcc"
#include "osl/pieceEval.tcc"
#include "osl/hash.tcc"
#include "osl/numSimpleEffect.tcc"
#include "osl/doUndoMoveLock.h"
#include "osl/doUndoMoveLock.tcc"

namespace osl
{
  // explicit template instantiation
  template EvalState<HashEffectState,PieceEval>;
  template DoUndoMoveLock::DoUndoMoveLock(EvalState<HashEffectState,PieceEval>&,
					  Move);

  template int PieceEval::computeDiffAfterMove<NumEffectState, BLACK>
  (const NumEffectState&, Move);
  template int PieceEval::computeDiffAfterMove<NumEffectState, WHITE>
  (const NumEffectState&, Move);
  template int PieceEval::computeDiffAfterTakeBack<NumEffectState, BLACK>
  (const NumEffectState&, Position);
  template int PieceEval::computeDiffAfterTakeBack<NumEffectState, WHITE>
  (const NumEffectState&, Position);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
