/* evalHashEffectState.cc
 */
#include "osl/evalHashEffectState.h"
#include "osl/eval.tcc"
#include "osl/pieceEval.tcc"
#include "osl/numSimpleEffect.tcc"

namespace osl
{
  // explicit template instantiation
  template EffectState<BitSimpleState,NumSimpleEffectTable<BitSimpleState> >;
  template HashState<NumEffectState,HashKey>;
  template EvalState<HashEffectState,PieceEval>;

  template
  int PieceEval::computeValWithMove<EvalState<HashEffectState,PieceEval>,BLACK>
  (EvalState<HashEffectState,PieceEval>& state,Move move) const;
  template
  int PieceEval::computeValWithMove<EvalState<HashEffectState,PieceEval>,WHITE>
  (EvalState<HashEffectState,PieceEval>& state,Move move) const;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
