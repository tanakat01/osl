#ifndef _COMPOSIT_EVAL_HASH_EFFECT_STATE_H
#define _COMPOSIT_EVAL_HASH_EFFECT_STATE_H
#include "osl/hashEffectState.h"
#include "osl/eval.h"
#include "osl/compositEval.h"

namespace osl{
  typedef EvalState<HashEffectState,CompositEval> CompositEvalHashEffectState;
}

#endif //  _COMPOSIT_EVAL_HASH_EFFECT_STATE_H
