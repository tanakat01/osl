/* showEffect.cc
 */
#include "osl/effect_action/showEffect.h"
#include <iostream>
namespace osl
{
  template <Player P>
  void effect_action::ShowEffect::doAction(Piece cur, Position)
  {
    os << cur << "\n";
  }
  template void effect_action::ShowEffect::doAction<BLACK>(Piece, Position);
  template void effect_action::ShowEffect::doAction<WHITE>(Piece, Position);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
