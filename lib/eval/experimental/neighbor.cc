/* neighbor.cc
 */
#include "osl/eval/experimental/neighbor.h"

template <class PieceProperty>
osl::eval::experimental::
Neighbor<PieceProperty>::Neighbor(Direction d1)
  : dir1(d1), dir2(d1)
{
}
template <class PieceProperty>
osl::eval::experimental::
Neighbor<PieceProperty>::Neighbor(Direction d1, Direction d2)
  : dir1(d1), dir2(d2)
{
}

template <class PieceProperty>
osl::CArray<int,PieceProperty::size> osl::eval::experimental::
Neighbor<PieceProperty>::index(const NumEffectState& state, PtypeO me, Position me_pos, PtypeO pair)
{
  const bool same = isPiece(pair) ? (getOwner(me) == getOwner(pair)) : true;
  const Ptype self = getPtype(me);
  const Ptype neighbor = getPtype(pair);
  const int pair_index = ((self - PTYPE_PIECE_MIN)*(PTYPE_MAX+1)+neighbor)*2+same;
  index_t ret = PieceProperty::index(state, me, me_pos);
  for (size_t i=0; i<ret.size(); ++i)
    ret[i] += pair_index * PieceProperty::dim;
  return ret;
}

template <class PieceProperty>
osl::CArray<int,PieceProperty::size> osl::eval::experimental::
Neighbor<PieceProperty>::index(Piece p, Direction d, const NumEffectState& state)
{
  assert(p.isPiece());
  const Position pos = Board_Table.nextPosition(p.owner(), p.position(), d);
  const Piece p2 = pos.isOnBoard() ? state.getPieceAt(pos) : Piece::EDGE(); // special care for UUL, UUR
  return index(state, p.ptypeO(), p.position(), p2.ptypeO());
}

template <class PieceProperty>
int osl::eval::experimental::
Neighbor<PieceProperty>::pieceValue(const NumEffectState& state, Piece p,
					   const Weights& values) const
{
  if (p.position().isPieceStand())
    return 0;
  int result = 0;
  result += weight(p.owner(), index(p, dir1, state), values);
  if (dir1 != dir2) {
    result += weight(p.owner(), index(p, dir2, state), values);
  }
  return result;
}

template <class PieceProperty>
int osl::eval::experimental::
Neighbor<PieceProperty>::eval(const NumEffectState& state,
				     const Weights& values) const
{
  int result = 0;
  for (int i=0; i<Piece::SIZE; ++i) {
    Piece p = state.getPieceOf(i);
    result += pieceValue(state, p, values);
  }
  return result;
}

template <class PieceProperty>
int osl::eval::experimental::
Neighbor<PieceProperty>::evalWithUpdate(const NumEffectState& state, Move moved, int last_value,
					       const Weights& values) const
{
  if (moved.ptype() == KING)
    return eval(state, values);

  const Position from = moved.from();
  const Position to = moved.to();
  const Player player = moved.player();

  int result = last_value;
  for (Direction d = dir1; true; d = dir2) {
    // [from-d, from, from+d]
    if (! from.isPieceStand()) {
      const Position from0 = Board_Table.nextPosition(alt(player), from, d);
      const Position from1 = Board_Table.nextPosition(player, from, d);
      if (from0 != to) {
	const Piece p0 = state.getPieceAt(from0);
	if (p0.isOnBoardByOwner(player)) {
	  result -= weight(player, index(state, p0.ptypeO(), p0.position(), moved.oldPtypeO()), values);
	  result += weight(player, index(state, p0.ptypeO(), p0.position(), PTYPEO_EMPTY), values);
	}
      }
      if (from1 != to) {
	const Piece p1 = state.getPieceAt(from1);
	result -= weight(player, index(state, moved.oldPtypeO(), moved.from(), p1.ptypeO()), values);
	if (p1.isOnBoardByOwner(alt(player))) {
	  result -= weight(alt(player), index(state, p1.ptypeO(), p1.position(), moved.oldPtypeO()), values);
	  result += weight(alt(player), index(state, p1.ptypeO(), p1.position(), PTYPEO_EMPTY), values);
	}
      }
    }
    // [to-d, to, to+d]
    const Position to0 = Board_Table.nextPosition(alt(player), to, d);
    const Position to1 = Board_Table.nextPosition(player, to, d);
    if (from.isPieceStand() || to0 != from) {
      const Piece p0 = state.getPieceAt(to0);
      if (p0.isOnBoardByOwner(player)) {
	result -= weight(player, index(state, p0.ptypeO(), p0.position(), moved.capturePtypeOSafe()), values);
	result += weight(player, index(state, p0.ptypeO(), p0.position(), moved.ptypeO()), values);
      }
      if (moved.capturePtype() != PTYPE_EMPTY)
	result -= weight(alt(player), index(state, moved.capturePtypeO(), moved.to(), p0.ptypeO()), values);
    } else {			// to0 == from
      result -= weight(player, index(state, moved.oldPtypeO(), moved.from(), moved.capturePtypeOSafe()), values);
      if (moved.capturePtype() != PTYPE_EMPTY)
	result -= weight(alt(player), index(state, moved.capturePtypeO(), moved.to(), moved.oldPtypeO()), values);
    }
    if (from.isPieceStand() || to1 != from) {
      const Piece p1 = state.getPieceAt(to1);
      result += weight(player, index(state, moved.ptypeO(), moved.to(), p1.ptypeO()), values);
      if (p1.isOnBoardByOwner(alt(player))) {
	result -= weight(alt(player), index(state, p1.ptypeO(), p1.position(), moved.capturePtypeOSafe()), values);
	result += weight(alt(player), index(state, p1.ptypeO(), p1.position(), moved.ptypeO()), values);
      }
    } else {			// to1 == from
      result += weight(player, index(state, moved.ptypeO(), moved.to(), PTYPEO_EMPTY), values);
    }
    if (d == dir2)
      break;
  }
  return result;
}

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template class Neighbor<U5<Identity,PositionX,PositionY,DefenseX,DefenseY> >;
    }
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
