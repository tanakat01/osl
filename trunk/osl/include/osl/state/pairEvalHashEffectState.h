#ifndef _PAIR_EVAL_HASH_EFFECT_STATE_H
#define _PAIR_EVAL_HASH_EFFECT_STATE_H
#include "osl/state/hashEffectState.h"
#include "osl/eval/evalState.h"
#include "osl/eval/piecePairEval.h"

namespace osl
{
namespace state
{
  typedef eval::EvalState<HashEffectState,eval::PiecePairEval> PairEvalHashEffectState;
} // namespace state
  using state::PairEvalHashEffectState;
} // namespace osl


#endif //  _PAIR_EVAL_HASH_EFFECT_STATE_H
