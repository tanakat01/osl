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
  (const EvalState<HashEffectState,PiecePairEval>& state,Move move) const;
  template
  int PiecePairEval::computeValWithMove<EvalState<HashEffectState,PiecePairEval>,WHITE>
  (const EvalState<HashEffectState,PiecePairEval>& state,Move move) const;

  template
  void PiecePairEval::doCaptureMove<EvalState<HashEffectState,PiecePairEval> >
  (const EvalState<HashEffectState,PiecePairEval>&,Position,Position,Piece,int) const;
  template
  void PiecePairEval::doDropMove<EvalState<HashEffectState,PiecePairEval> >
  (const EvalState<HashEffectState,PiecePairEval>&,Position,Ptype) const;
  template
  void PiecePairEval::doSimpleMove<EvalState<HashEffectState,PiecePairEval> >
  (const EvalState<HashEffectState,PiecePairEval>&,Position,Position,int) const;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
