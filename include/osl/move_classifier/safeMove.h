/* safeMove.h
 */
#ifndef _MOVE_CLASSIFIER_SAFE_MOVE_H
#define _MOVE_CLASSIFIER_SAFE_MOVE_H
#include "osl/position.h"
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/piece.h"
#include "osl/move_classifier/kingOpenMove.h"
namespace osl
{
  namespace move_classifier
  {
    /**
     * 元々，手番の玉に王手がかかっていない状態で自殺手でないことをチェック.
     * DropMoveの時には呼ばない
     */
    template <Player P>
    struct SafeMove
    {
      template <class State>
      static bool isSafeMove(const State& state, 
			     Ptype ptype,Position from,Position to)
      {
	assert(! isOffBoard(from));
	assert(getOwner(state.getPieceOnBoard(from)) == P);
	/**
	 * 元々王手がかかっていないと仮定しているので，自分を
	 * 取り除いた上でhasEffectByを呼ばなくても良い
	 */
	if (ptype==KING)
	  return ! state.template hasEffectBy<PlayerTraits<P>::opponent>(to);
	return ! KingOpenMove<P>::isKingOpenMove(state,ptype,from,to);
      }
    };
  }
}
#endif /* _MOVE_CLASSIFIER_SAFE_MOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
