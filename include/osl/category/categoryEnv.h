/* categoryEnv.h
 */
#ifndef _CATEGORYENV_H
#define _CATEGORYENV_H

#include "numEffectState.h"
namespace osl
{
  namespace category
  {
    struct CategoryEnv
    {
      typedef NumEffectState state_t;
      const state_t& curState;
      const Move *moves;
      int cur;
      bool hasLastMove() const
      {
	return cur >= 1;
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
