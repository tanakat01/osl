/* promotion.h
 */
#ifndef _MOVE_ORDER_PROMOTION_H
#define _MOVE_ORDER_PROMOTION_H
#include "osl/move.h"

namespace osl
{
  namespace move_order
  {
    /**
     * 成る手を優先
     */
    struct Promotion
    {
      bool operator()(Move l, Move r) const
      {
	const int promotion_l = getPromoteMask(l);
	const int promotion_r = getPromoteMask(r);

	return promotion_l > promotion_r;
      }
    };
  } // namespace move_order
} // namespace osl

#endif /* _MOVE_ORDER_PROMOTION_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
