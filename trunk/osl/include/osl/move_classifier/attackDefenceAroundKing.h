/* attackDefenceAroundKing.h
 */
#ifndef _ATTACK_DEFENCE_AROUND_KING_MC_H
#define _ATTACK_DEFENCE_AROUND_KING_MC_H

#include "osl/simpleState.h"
#include "osl/direction.h"
#include "osl/neighboring25.h"
#include "osl/category/categoryTraits.h"

namespace osl
{
  namespace move_classifier
  {
    /**
     * 玉の周辺 5x5 の領域に利きをつける手
     * - P は move の player と一般には一致しないので注意
     * - TODO 5x5 の領域での駒の移動も含めた方が良いか？
     * -- Open Moves?
     * -- 駒取り
     * -- (予め)合い駒の位置に置いておく
     */
    template <Player P>
    struct AttackDefenceAroundKing : public category::FixedProbabilityCategory
    {
      static bool
      isMember(const SimpleState& state, Move move)
      {
	const PtypeO ptypeO = getPtypeO (move) ;
	Position from = getTo (move);
	Position king = state.template getKingPosition <P> ();
	
	return Neighboring25::hasEffectToNeighboring25 (state,
							ptypeO,
							from,
							king);
      }
      
      static const char *getName() { return "AttackDefenceAroundKing"; }
    };
  } // namespace move_classifier
  
} // namespace osl

#endif /* _ATTACK_DEFENCE_AROUND_KING_MC_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
