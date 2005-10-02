/* selectPromotable.h
 */
#ifndef _SELECT_PROMOTABLE_H
#define _SELECT_PROMOTABLE_H

#include "osl/piece.h"
namespace osl
{
  namespace effect_action
  {
    /**
     * 成れる駒を探す
     */
    struct SelectPromotable
    {
      Piece result;
      SelectPromotable() : result(Piece::EMPTY())
      {
      }
      template <Player P>
      void doAction(Piece cur, Position)
      {
	if (canPromote(cur.ptype()))
	  result = cur;
      }
    };

  } // namespace effect_action
} // namespace osl

#endif /* _SELECT_PROMOTABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
