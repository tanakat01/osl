#ifndef _COMPOSIT_EVAL_HASH_EFFECT_STATE_H
#define _COMPOSIT_EVAL_HASH_EFFECT_STATE_H
#include "osl/state/hashEffectState.h"
#include "osl/eval/evalState.h"
#include "osl/eval/compositEval.h"

namespace osl
{
namespace state
{
  typedef eval::EvalState<HashEffectState,eval::CompositEval> CompositEvalHashEffectState;
} // namespace state
  using state::CompositEvalHashEffectState;
} // namespace osl

#endif //  _COMPOSIT_EVAL_HASH_EFFECT_STATE_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
