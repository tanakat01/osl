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
      SelectPromotable() : result(PIECE_EMPTY)
      {
      }
      template <Player P>
      void doAction(Piece cur, Position)
      {
	if (canPromote(getPtype(cur)))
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
