#ifndef _PAIR_EVAL_HASH_EFFECT_STATE_H
#define _PAIR_EVAL_HASH_EFFECT_STATE_H
#include "osl/hashEffectState.h"
#include "osl/eval.h"
#include "osl/piecePairEval.h"

namespace osl{
  typedef EvalState<HashEffectState,PiecePairEval> PairEvalHashEffectState;
}

#endif //  _PAIR_EVAL_HASH_EFFECT_STATE_H
