/* categoryEnv.h
 */
#ifndef _CATEGORYENV_H
#define _CATEGORYENV_H

#include "osl/numEffectState.h"
#include "osl/MoveStack.h"
namespace osl
{
  namespace category
  {
    class CategoryEnv
    {
      typedef NumEffectState effect_state_t;
      const effect_state_t& curState;
      MoveStack& curMoves;
    public:
      CategoryEnv(const effect_state_t& s, const MoveStack& m)
	: curState(s), curMoves(m)
      {
      }
      const MoveStack& moves() const { return curMoves; }
      const NumEffectState& state() const { return curState; }
    };
  } // namespace category
} // namespace osl


#endif /* _CATEGORYENV_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
