/* categoryEnv.h
 */
#ifndef _CATEGORYENV_H
#define _CATEGORYENV_H

#include "osl/numEffectState.h"
namespace osl
{
  namespace category
  {
    struct CategoryEnv
    {
      typedef NumEffectState effect_state_t;
      const effect_state_t& curState;
      const Move *moves;
      int cur;

      CategoryEnv(const effect_state_t& s, const Move *m, int c)
	: curState(s), moves(m), cur(c)
      {
      }
      /** @param last lastLastMove if 2 */
      bool hasLastMove(int last=1) const { return cur >= last; }
      Move lastMove(int last=1) const
      {
	assert(hasLastMove(last));
	return moves[cur-last];
      }
      const NumEffectState& state() const
      {
	return curState;
      }
    };
  } // namespace category
} // namespace osl


#endif /* _CATEGORYENV_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
