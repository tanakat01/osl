/* attackDefenceAroundKing.h
 */
/**
 * 玉の周辺 5x5 の領域に利きをつける手
 * - TODO 5x5 の領域への駒の移動も含めた方が良いか？
 * -- Open Moves?
 * -- 駒取り
 * -- (予め)合い駒の位置に置いておく
 */
#ifndef _ATTACKDEFENCEAROUNDKING_H
#define _ATTACKDEFENCEAROUNDKING_H

#include "osl/simpleState.h"
#include "osl/direction.h"
#include "osl/move_classifier/neighboring25.h"

namespace osl
{
  template <Player P>
  struct AttackDefenceAroundKing
  {

    static bool
    isMember(const SimpleState& state, Move move)
    {
      PtypeO ptypeO = getPtypeO (move) ;
      Position from = getTo (move),
	to = state.template getKingPosition <P> ();

      return Neighboring25::hasEffectToNeighboring25 (state,
						      ptypeO,
						      from,
						      to);
    }
  };
  
} // namespace osl

#endif /* _ATTACKDEFENCEAROUNDKING_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
