/* numEffectState.h
 */
#ifndef _NUM_EFFECT_STATE_H
#define _NUM_EFFECT_STATE_H

#include "osl/bitSimpleState.h"
#include "osl/numSimpleEffect.h"

namespace osl{
  typedef EffectState<BitSimpleState,NumSimpleEffectTable<BitSimpleState> > NumEffectState;
}


#endif /* _NUM_EFFECT_STATE_H */
