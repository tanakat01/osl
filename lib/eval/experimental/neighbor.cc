/* neighbor.cc
 */
#include "osl/eval/experimental/neighbor.h"

template <class PieceProperty, osl::Direction dir1, osl::Direction dir2>
osl::CArray<int,PieceProperty::size> osl::eval::experimental::
Neighbor<PieceProperty,dir1,dir2>::index(const NumEffectState& state, PtypeO me, Position me_pos, PtypeO pair)
{
  const bool same = isPiece(pair) ? (getOwner(me) == getOwner(pair)) : true;
  const Ptype self = getPtype(me);
  const Ptype neighbor = getPtype(pair);
  const int pair_index = ((self - PTYPE_PIECE_MIN)*(PTYPE_MAX+1)+neighbor)*2+same;
  index_t ret;
  PieceProperty::index(state, me, me_pos, &ret[0]);
  for (size_t i=0; i<ret.size(); ++i)
    ret[i] += pair_index * PieceProperty::dim;
  return ret;
}

template <class PieceProperty, osl::Direction dir1, osl::Direction dir2>
osl::CArray<int,PieceProperty::size> osl::eval::experimental::
Neighbor<PieceProperty,dir1,dir2>::index(Piece p, Direction d, const NumEffectState& state)
{
  assert(p.isPiece());
  const Position pos = Board_Table.nextPosition(p.owner(), p.position(), d);
  const Piece p2 = pos.isOnBoard() ? state.getPieceAt(pos) : Piece::EDGE(); // special care for UUL, UUR
  return index(state, p.ptypeO(), p.position(), p2.ptypeO());
}

template <class PieceProperty, osl::Direction dir1, osl::Direction dir2>
template <osl::Player P, osl::Direction D>
osl::CArray<int,PieceProperty::size> osl::eval::experimental::
Neighbor<PieceProperty,dir1,dir2>::index(Piece p, const NumEffectState& state)
{
  assert(p.isPiece());
  assert(p.owner() == P);
  assert(D == dir1 || D == dir2);
  const Position pos = p.position() + DirectionPlayerTraits<D,P>::offset();
  const Piece p2 = (D == UUR && !pos.isOnBoard()) ? Piece::EDGE() : state.getPieceAt(pos); // special care for UUL, UUR
  return index(state, p.ptypeO(), p.position(), p2.ptypeO());
}

template <class PieceProperty, osl::Direction dir1, osl::Direction dir2>
int osl::eval::experimental::
Neighbor<PieceProperty,dir1,dir2>::
pieceValue(const NumEffectState& state, Piece p, const Weights& values)
{
  if (! p.isPiece() || p.position().isPieceStand())
    return 0;
  int result = 0;
  result += weight(p.owner(), index(p, dir1, state), values);
  if (dir1 != dir2) {
    result += weight(p.owner(), index(p, dir2, state), values);
  }
  return result;
}

template <class PieceProperty, osl::Direction dir1, osl::Direction dir2>
int osl::eval::experimental::
Neighbor<PieceProperty,dir1,dir2>::
eval(const NumEffectState& state, const Weights& values)
{
  int result = 0;
#if 0
  for (int i=0; i<Piece::SIZE; ++i) {
    Piece p = state.getPieceOf(i);
    result += pieceValue(state, p, values);
  }
#else
  PieceMask black = state.getOnBoardMask(BLACK);
  while (black.any()) {
    const int i = black.takeOneBit();
    const Piece p = state.getPieceOf(i);
    result += weight(BLACK, index<BLACK,dir1>(p, state), values);
    if (dir1 != dir2)
      result += weight(BLACK, index<BLACK,dir2>(p, state), values);    
  }
  PieceMask white = state.getOnBoardMask(WHITE);
  while (white.any()) {
    const int i = white.takeOneBit();
    const Piece p = state.getPieceOf(i);
    result += weight(WHITE, index<WHITE,dir1>(p, state), values);
    if (dir1 != dir2)
      result += weight(WHITE, index<WHITE,dir2>(p, state), values);
  }
#endif
  return result;
}

template <class PieceProperty, osl::Direction dir1, osl::Direction dir2>
template <osl::Player P, osl::Direction D>
int osl::eval::experimental::
Neighbor<PieceProperty,dir1,dir2>::
update(const NumEffectState& state, Move moved, const Weights& values) 
{
  assert(P == moved.player());
  const Position from = moved.from();
  const Position to = moved.to();
  int result = 0;
  const Player O = PlayerTraits<P>::opponent;

  // [from-d, from, from+d]
  if (! from.isPieceStand()) {
    const Position from0 = from + DirectionPlayerTraits<D,O>::offset();
    const Position from1 = from + DirectionPlayerTraits<D,P>::offset();
    if (from0 != to) {
      const Piece p0 = state.getPieceAt(from0);
      if (p0.isOnBoardByOwner(P)) {
	result -= weight(P, index(state, p0.ptypeO(), p0.position(), moved.oldPtypeO()), values);
	result += weight(P, index(state, p0.ptypeO(), p0.position(), PTYPEO_EMPTY), values);
      }
    }
    if (from1 != to) {
      const Piece p1 = state.getPieceAt(from1);
      result -= weight(P, index(state, moved.oldPtypeO(), from, p1.ptypeO()), values);
      if (p1.isOnBoardByOwner(O)) {
	result -= weight(O, index(state, p1.ptypeO(), p1.position(), moved.oldPtypeO()), values);
	result += weight(O, index(state, p1.ptypeO(), p1.position(), PTYPEO_EMPTY), values);
      }
    }
  }
  // [to-d, to, to+d]
  const Position to0 = to + DirectionPlayerTraits<D,O>::offset();
  const Position to1 = to + DirectionPlayerTraits<D,P>::offset();
  if (from.isPieceStand() || to0 != from) {
    const Piece p0 = state.getPieceAt(to0);
    if (p0.isOnBoardByOwner(P)) {
      result -= weight(P, index(state, p0.ptypeO(), p0.position(), moved.capturePtypeOSafe()), values);
      result += weight(P, index(state, p0.ptypeO(), p0.position(), moved.ptypeO()), values);
    }
    if (moved.capturePtype() != PTYPE_EMPTY)
      result -= weight(O, index(state, moved.capturePtypeO(), to, p0.ptypeO()), values);
  } else {			// to0 == from
    result -= weight(P, index(state, moved.oldPtypeO(), from, moved.capturePtypeOSafe()), values);
    if (moved.capturePtype() != PTYPE_EMPTY)
      result -= weight(O, index(state, moved.capturePtypeO(), to, moved.oldPtypeO()), values);
  }
  if (from.isPieceStand() || to1 != from) {
    const Piece p1 = state.getPieceAt(to1);
    result += weight(P, index(state, moved.ptypeO(), to, p1.ptypeO()), values);
    if (p1.isOnBoardByOwner(O)) {
      result -= weight(O, index(state, p1.ptypeO(), p1.position(), moved.capturePtypeOSafe()), values);
      result += weight(O, index(state, p1.ptypeO(), p1.position(), moved.ptypeO()), values);
    }
  } else {			// to1 == from
    result += weight(P, index(state, moved.ptypeO(), to, PTYPEO_EMPTY), values);
  }
  return result;
}

template <class PieceProperty, osl::Direction dir1, osl::Direction dir2>
template <osl::Player P>
int osl::eval::experimental::
Neighbor<PieceProperty,dir1,dir2>::
evalWithUpdate(const NumEffectState& state, Move moved, int last_value,
	       const Weights& values) 
{
  if (moved.ptype() == KING)
    return eval(state, values);

  int result = last_value;
  result += update<P, dir1>(state, moved, values);
  if (dir1 != dir2)
    result += update<P, dir2>(state, moved, values);
  return result;
}

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template class Neighbor<U5<Identity,PositionX,PositionY,DefenseX,DefenseY>, U>;
      template class Neighbor<U5<Identity,PositionX,PositionY,DefenseX,DefenseY>, UL,UR>;
      template class Neighbor<U5<Identity,PositionX,PositionY,DefenseX,DefenseY>, L,R>;
      template class Neighbor<U5<Identity,PositionX,PositionY,DefenseX,DefenseY>, DL,DR>;
      template class Neighbor<U5<Identity,PositionX,PositionY,DefenseX,DefenseY>, D>;
      template class Neighbor<U5<Identity,PositionX,PositionY,DefenseX,DefenseY>, UUL,UUR>;
    }
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
