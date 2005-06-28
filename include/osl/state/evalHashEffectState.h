#ifndef _EVAL_HASH_EFFECT_STATE_H
#define _EVAL_HASH_EFFECT_STATE_H
#include "osl/state/hashEffectState.h"
#include "osl/eval/evalState.h"
#include "osl/eval/pieceEval.h"

namespace osl
{
  namespace state
  {
    /**
     * (sample) 探索では使われていない
     */
    typedef eval::EvalState<HashEffectState,PieceEval> EvalHashEffectState;
  } // namespace state
  using state::EvalHashEffectState;
} // namespace osl

#endif //  _EVAL_HASH_EFFECT_STATE_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
