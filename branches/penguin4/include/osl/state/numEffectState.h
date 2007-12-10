/* numEffectState.h
 */
#ifndef _NUM_EFFECT_STATE_H
#define _NUM_EFFECT_STATE_H

#include "osl/state/pawnMaskState.h"
#include "osl/effect/numSimpleEffect.h"

namespace osl
{
namespace state
{
  typedef effect::NumSimpleEffect<PawnMaskState> NumEffectState;
} // namespace state
  using state::NumEffectState;
} // namespace osl


#endif /* _NUM_EFFECT_STATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
