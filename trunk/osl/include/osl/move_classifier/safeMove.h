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
       * 元々，手番の玉に王手がかかっていない状態で自殺手でないことをチェック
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
#if 1
	return ! KingOpenMove<P>::isKingOpenMove(state,ptype,from,to);
#else	
	Position kingPosition=state.template getKingPosition<P>();
	assert(!state.template hasEffectBy<PlayerTraits<P>::opponent>(kingPosition) ||
	       (std::cout << state << std::endl << ptype << std::endl << from << std::endl << to << std::endl,0));
	/**
	 * openになってしまうかどうかのチェック
	 */
	Offset offset=directionTable.getShortOffsetNotKnight(positionDiff(kingPosition,from));
	/**
	 * 移動元が王の8方向でないか
	 * openにならない
	 */
	if(offset==OFFSET_ZERO ||
	   offset==directionTable.getShortOffsetNotKnight(positionDiff(kingPosition,to)))
	  return true;
#if 0
	Position pos=kingPosition-offset;
	/**
	 * 次のループは必ず終了するはず
	 */
	for(;isEmpty(state.getPieceAt(pos));pos-=offset){
	  assert(isOnBoard(pos));
	}
	if(pos!=from) return true;
#else
	if(!state.isEmptyBetween(from,kingPosition,offset,true)) return true;
#endif
	Position pos=from;
	Piece p;
	for(pos-=offset;isEmpty(p=state.getPieceAt(pos));pos-=offset){
	  assert(isOnBoard(pos));
	}
	/**
	 * そのptypeoがそのoffsetを動きとして持つか
	 * 注: 持つ => safe でない => false を返す
	 */
#if 0
	if (isEdge(p) || (getOwner(p) == P))
	  return true;
#else
	if (!isOnBoardBy<P>(p))
	  return true;
#endif
	return ! hasEffect(ptypeTable.getEffect(getPtypeO(p),pos,kingPosition));
#endif
      }
    };
  }
}
#endif /* _MOVE_CLASSIFIER_SAFE_MOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
