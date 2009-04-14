/* allMobility.h
 */
#ifndef _ALLMOBILITY_H
#define _ALLMOBILITY_H

#include "osl/state/numEffectState.h"
namespace osl
{
  namespace mobility
  {
    struct AllMobility
    {
      static int count(const NumEffectState& state, Piece);
    };
  }
}

#endif /* _ALLMOBILITY_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
