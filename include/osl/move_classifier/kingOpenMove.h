/* kingOpenMove.h
 */
#ifndef _MOVE_CLASSIFIER_KING_OPEN_MOVE_H
#define _MOVE_CLASSIFIER_KING_OPEN_MOVE_H
#include "osl/position.h"
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/piece.h"
namespace osl
{
  namespace move_classifier
  {
    /**
     * - Pの王をopen checkにする手でないことをチェック
     *   P==move playerの時は自殺手かどうかのチェックに使う
     *      王が動く場合には呼ばない
     *   P!=move playerの時は通常のopen checkかどうかに使う
     *  DropMoveの時には呼ばない
     */
    template <Player P>
    struct KingOpenMove
    {
      template <class State>
      static bool isKingOpenMove(const State& state, 
				 Ptype ptype,Position from,Position to)
      {
	assert(! isOffBoard(from));
	Position kingPosition=state.template getKingPosition<P>();
	/**
	 * 守っている玉が動く状況では呼ばない
	 */
	assert(kingPosition != from);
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
	  return false;
	if(!state.isEmptyBetween(from,kingPosition,offset,true)) return false;
	Position pos=from;
	Piece p;
	for(pos-=offset;isEmpty(p=state.getPieceAt(pos));pos-=offset){
	  assert(isOnBoard(pos));
	}
	/**
	 * そのptypeoがそのoffsetを動きとして持つか
	 * 注: 持つ => safe でない => false を返す
	 */
	if (!isOnBoardBy<PlayerTraits<P>::opponent>(p))
	  return false;
	return hasEffect(ptypeTable.getEffect(getPtypeO(p),pos,kingPosition));
      }
    };
  }
}
#endif /* _MOVE_CLASSIFIER_NOT_KING_OPEN_MOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
