/* captureEstimation.h
 */
#ifndef _MOVE_ORDER_CAPTUREESTIMATION_H
#define _MOVE_ORDER_CAPTUREESTIMATION_H

#include "osl/move_order/promotion.h"
#include "osl/numEffectState.h"
#include "osl/pieceEval.h"
namespace osl
{
  namespace move_order
  {
    struct CaptureEstimation
    {
      const NumEffectState& state;
      explicit CaptureEstimation(const NumEffectState& s) : state(s)
      {
      }
      bool operator()(Move l, Move r) const
      {
	const Ptype capture_ptype_l = getCapturePtype(l);
	const Ptype capture_ptype_r = getCapturePtype(r);

	const Ptype old_ptype_l = getOldPtype(l);
	const Ptype old_ptype_r = getOldPtype(r);

	const Player turn = getPlayer(l);
	
	int value_l = ptypeEvalTable.getVal(capture_ptype_l);
	if (state.hasEffectBy(alt(turn), getTo(l)))
	  value_l -= ptypeEvalTable.getVal(old_ptype_l);
	int value_r = ptypeEvalTable.getVal(capture_ptype_r);
	if (state.hasEffectBy(alt(turn), getTo(r)))
	  value_r -= ptypeEvalTable.getVal(old_ptype_r);
	
	// 実入の大きそうな手から指す
	if (value_l != value_r)
	  return value_l > value_r;

	// 成る手から読む
	return Promotion()(l, r);
      }
    };
  } // namespace move_order
} // namespace osl


#endif /* _MOVE_ORDER_CAPTUREESTIMATION_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
