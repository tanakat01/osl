/* categoryEnv.h
 */
#ifndef _CATEGORYENV_H
#define _CATEGORYENV_H

#include "osl/numEffectState.h"
#include "osl/moveStack.h"
namespace osl
{
  namespace category
  {
    struct CategoryEnv
    {
      typedef NumEffectState effect_state_t;
      const effect_state_t *state;
      int limit;
      const MoveStack *history;
      // KillerMoveTable *killers ...

      CategoryEnv(const effect_state_t *s, int l, const MoveStack *h)
	: state(s), limit(l), history(h)
      {
      }
    };
  } // namespace category
} // namespace osl


#endif /* _CATEGORYENV_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
