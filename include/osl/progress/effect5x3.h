/* effect5x3.h
 */
#ifndef PROGRESS_EFFECT5X3_H
#define PROGRESS_EFFECT5X3_H

#include "osl/state/numEffectState.h"
namespace osl
{
  namespace progress
  {
    struct Centering5x3
    {
      static const Position adjustCenter(Position);
    };
    struct Effect5x3
    {
      static int makeProgress(Player defense, const NumEffectState&);
    };
  }
}

#endif /* PROGRESS_EFFECT5X3_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
