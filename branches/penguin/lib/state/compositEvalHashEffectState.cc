/* compositEvalHashEffectState.cc
 */
#include "osl/state/compositEvalHashEffectState.h"
#include "osl/eval/evalState.tcc"
#include "osl/eval/piecePairEval.h"
#include "osl/hash/hashState.tcc"
#include "osl/effect/numSimpleEffect.tcc"
#include "osl/apply_move/doUndoMoveLock.h"
#include "osl/apply_move/doUndoMoveLock.tcc"

namespace osl
{
  // 後で移動すること
  const int eval::CompositEval::pieceBias;
  const int eval::CompositEval::progressMax;

  // explicit template instantiation
  template class eval::EvalState<state::HashEffectState,eval::CompositEval>;
  template apply_move::DoUndoMoveLock::DoUndoMoveLock(eval::EvalState<state::HashEffectState,eval::CompositEval>&, Move);
  
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
