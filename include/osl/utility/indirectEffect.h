#ifndef _INDIRECTEFFECT_H
#define _INDIRECTEFFECT_H
#include "osl/player.h"
#include "osl/position.h"
#include "osl/numEffectState.h"
namespace osl
{
  class PieceVector;
  namespace utility
  {
    /**
     * 間接利きを求める
     */
    struct IndirectEffect
    {
      /**
       * target に対する間接利きのある Piece を out に求める
       */
      static void find(const NumEffectState&, 
		       Player, Position target, PieceVector& out);
      static int count(const NumEffectState&, Player, Position target);
    };
  } // namespace utility
} // namespace osl

#endif /* _INDIRECTEFFECT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
