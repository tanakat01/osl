/* attackDefenceAroundKing.h
 */
#ifndef _ATTACK_DEFENCE_AROUND_KING_CAT_H
#define _ATTACK_DEFENCE_AROUND_KING_CAT_H

#include "osl/simpleState.h"
#include "osl/direction.h"
#include "osl/neighboring25.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/categoryEnv.h"
#include "osl/category/standardMoveGenerator.h"

namespace osl
{
  namespace category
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
    struct AttackDefenceAroundKing : public FixedProbabilityCategory
    {
      static const FixedValueTable probTable; // 500;
      /**
       * 玉 P の周辺 5x5 の領域での攻防に関する手
       * - 現在は利きをつける手のみ
       */
      static const char *getName() { return "AttackDefenceAroundKing"; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	const PtypeO ptypeO = getPtypeO (move);
	Position from = getTo (move);
	Position king = env.state->template getKingPosition <P> ();
	
	return Neighboring25::hasEffectToNeighboring25 (*env.state,
							ptypeO,
							from,
							king);
      }
    };
    
  }// namespace category
}// namespace osl
#endif /* _ATTACKDEFENCEAROUNDKING_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
