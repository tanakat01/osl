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
  assert(! from.isPieceStand());
  Position king_position=state.template getKingPosition<P>();
  if (king_position.isPieceStand())
    return false;
  /**
   * 守っている玉が動く状況では呼ばない
   */
  assert(king_position != from);
  /**
   * openになってしまうかどうかのチェック
   */
  Offset offset=Direction_Table.getShortOffsetNotKnight(Offset32(king_position,from));
  /**
   * 移動元が王の8方向でないか
   * openにならない
   */
  if(offset.zero() ||
     offset==Direction_Table.getShortOffsetNotKnight(Offset32(king_position,to)))
    return false;
  if(!state.isEmptyBetween(from,king_position,offset,true)) return false;
  Position pos=from;
  Piece p;
  for(pos-=offset;;pos-=offset){
    // TODO: exceptFor を毎回チェックする必要があるのはoffset方向の時だけ
    if (! ((hasException && (pos == exceptFor)) 
	   || (p=state.getPieceAt(pos), p.isEmpty())))
      break;
    assert(pos.isOnBoard());
  }
  /**
   * そのptypeoがそのoffsetを動きとして持つか
   * 注: 持つ => safe でない => false を返す
   */
  if (! p.isOnBoardByOwner<PlayerTraits<P>::opponent>())
    return false;
  return Ptype_Table.getEffect(p.ptypeO(),pos,king_position).hasEffect();
}
template <osl::Player P>
bool osl::move_classifier::KingOpenMove<P>::
isMember(const SimpleState& state, Ptype ptype,Position from,Position to)
{
  return isMember<false>(state, ptype, from, to, Position::STAND());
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
