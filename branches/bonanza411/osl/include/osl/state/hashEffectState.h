#ifndef _HASH_EFFECT_STATE_H
#define _HASH_EFFECT_STATE_H
#include "osl/state/numEffectState.h"
#include "osl/hash/hashState.h"

namespace osl
{
namespace state
{
  typedef hash::HashState<NumEffectState> HashEffectState;
} // namespace state
  using state::HashEffectState;
} // namespace osl


#endif //  _HASH_EFFECT_STATE_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
