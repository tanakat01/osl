#include "osl/trace.h"
OSL_TRACE;

#include "osl/move_classifier/kingOpenMove.h"
#include "osl/simpleState.h"
namespace osl
{
  // explicit template instantiation
  template struct move_classifier::KingOpenMove<BLACK>;
  template struct move_classifier::KingOpenMove<WHITE>;
}

template <osl::Player P>
template <bool hasException>
bool osl::move_classifier::KingOpenMove<P>::
isMember(const SimpleState& state, Ptype ptype,Position from, Position to,
	 Position exceptFor)
{
  assert(! isOffBoard(from));
  Position kingPosition=state.template getKingPosition<P>();
  /**
   * kingPositionがoffboardの可能性も考える
   */
  if(isOffBoard(kingPosition)) return false;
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
  for(pos-=offset;;pos-=offset){
    // TODO: exceptFor を毎回チェックする必要があるのはoffset方向の時だけ
    if (! ((hasException && (pos == exceptFor)) 
	   || isEmpty(p=state.getPieceAt(pos))))
      break;
    assert(isOnBoard(pos));
  }
  /**
   * そのptypeoがそのoffsetを動きとして持つか
   * 注: 持つ => safe でない => false を返す
   */
  if (! isOnBoardByOwner<PlayerTraits<P>::opponent>(p))
    return false;
  return hasEffect(ptypeTable.getEffect(getPtypeO(p),pos,kingPosition));
}
template <osl::Player P>
bool osl::move_classifier::KingOpenMove<P>::
isMember(const SimpleState& state, Ptype ptype,Position from,Position to)
{
  return isMember<false>(state, ptype, from, to, OFFBOARD);
}

template <osl::Player P>
bool osl::move_classifier::KingOpenMove<P>::
isMember(const SimpleState& state, Ptype ptype,Position from,
	 Position to, Position exceptFor)
{
  return isMember<true>(state, ptype, from, to, exceptFor);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
