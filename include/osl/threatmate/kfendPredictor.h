/* kfendPredictor.h
 */
#ifndef _KFENDPREDICTOR_H
#define _KFENDPREDICTOR_H

#include "osl/state/numEffectState.h"
#include "osl/effect_util/neighboring8Direct.h"

namespace osl
{
  namespace threatmate
  {
    class KfendPredictor
    {
    public:
      bool predict(const NumEffectState& state, const Move move);
    };
  
    bool KfendPredictor::predict(const NumEffectState& state, 
				 const Move move){
      const Player turn = state.getTurn();
      const Position opKingPosition = state.getKingPosition(alt(turn));

      // Capture Piece
      if (move.capturePtype())
	return true;

      // Add Effect for King's Neighboring8
      if ( Neighboring8Direct::hasEffect(state, newPtypeO(turn, move.ptype()),
					 move.to(), opKingPosition) ) 
	return true;
      return false;
    }
  } // namespace threatmate
} // namespace osl

#endif /* _KFENDPREDICTOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
