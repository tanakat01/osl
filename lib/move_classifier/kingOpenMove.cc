#include "osl/move_classifier/kingOpenMove.h"
#include "osl/simpleState.h"
namespace osl
{
  // explicit template instantiation
  template struct move_classifier::KingOpenMove<BLACK>;
  template struct move_classifier::KingOpenMove<WHITE>;
}

template <osl::Player P>
bool osl::move_classifier::KingOpenMove<P>::
isKingOpenMove(const SimpleState& state, Ptype ptype,Position from,Position to)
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
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
