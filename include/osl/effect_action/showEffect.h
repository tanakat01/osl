/* showEffect.h
 */
#ifndef _SHOW_EFFECT_H
#define _SHOW_EFFECT_H

#include "osl/piece.h"
#include <iostream>
namespace osl
{
  namespace effect_action
  {
    /**
     * 利きを表示する
     */
    struct ShowEffect
    {
      std::ostream& os;
      ShowEffect(std::ostream& o) : os(o)
      {
      }
      template <Player P>
      void doAction(Piece cur, Position)
      {
	os << cur << "\n";
      }
    };

  } // namespace effect_action
} // namespace osl

#endif /* _SHOW_EFFECT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
