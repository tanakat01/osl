/* compositEvalHashEffectState.cc
 */
#include "osl/compositEvalHashEffectState.h"
#include "osl/eval.tcc"
#include "osl/pieceEval.tcc"
#include "osl/piecePairEval.h"
#include "osl/piecePairEval.tcc"
#include "osl/hash.tcc"
#include "osl/numSimpleEffect.tcc"
#include "osl/doUndoMoveLock.h"
#include "osl/doUndoMoveLock.tcc"

namespace osl
{
  // 後で移動すること
  int CompositEval::pieceBias=8;

  // explicit template instantiation
  template EvalState<HashEffectState,CompositEval>;
  template DoUndoMoveLock::DoUndoMoveLock(EvalState<HashEffectState,CompositEval>&,
					  Move);


  template
  int CompositEval::computeValWithMove<EvalState<HashEffectState,CompositEval>,BLACK>
  (const EvalState<HashEffectState,CompositEval>& state,Move move) const;
  template
  int CompositEval::computeValWithMove<EvalState<HashEffectState,CompositEval>,WHITE>
  (const EvalState<HashEffectState,CompositEval>& state,Move move) const;

  template
  void PiecePairEval::doCaptureMove<EvalState<HashEffectState,CompositEval> >
  (const EvalState<HashEffectState,CompositEval>&,Position,Position,Piece,int) const;
  template
  void PiecePairEval::doDropMove<EvalState<HashEffectState,CompositEval> >
  (const EvalState<HashEffectState,CompositEval>&,Position,Ptype) const;
  template
  void PiecePairEval::doSimpleMove<EvalState<HashEffectState,CompositEval> >
  (const EvalState<HashEffectState,CompositEval>&,Position,Position,int) const;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
