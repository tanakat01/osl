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

  template
  int PieceEval::computeValWithMove<EvalState<HashEffectState,PieceEval>,BLACK>
  (const EvalState<HashEffectState,PieceEval>& state,Move move) const;
  template
  int PieceEval::computeValWithMove<EvalState<HashEffectState,PieceEval>,WHITE>
  (const EvalState<HashEffectState,PieceEval>& state,Move move) const;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
