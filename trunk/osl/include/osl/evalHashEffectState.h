#ifndef _EVAL_HASH_EFFECT_STATE_H
#define _EVAL_HASH_EFFECT_STATE_H
#include "osl/bitSimpleState.h"
#include "osl/numSimpleEffect.h"
#include "osl/hash.h"
#include "osl/eval.h"
#include "osl/pieceEval.h"
namespace osl{
  typedef EffectState<BitSimpleState,NumSimpleEffectTable<BitSimpleState> > NumEffectState;
  typedef HashState<NumEffectState,HashKey> HashEffectState;
  typedef EvalState<HashEffectState,PieceEval> EvalHashEffectState;
}
#endif //  _EVAL_HASH_EFFECT_STATE_H
