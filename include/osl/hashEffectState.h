#ifndef _HASH_EFFECT_STATE_H
#define _HASH_EFFECT_STATE_H
#include "osl/bitSimpleState.h"
#include "osl/numSimpleEffect.h"
#include "osl/hash.h"

namespace osl{
  typedef EffectState<BitSimpleState,NumSimpleEffectTable<BitSimpleState> > NumEffectState;
  typedef HashState<NumEffectState,HashKey> HashEffectState;
}

#endif //  _HASH_EFFECT_STATE_H
