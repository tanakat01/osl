/* piecePairKing.cc
 */
#include "osl/eval/ml/piecePairKing.h"
#include "osl/eval/ml/weights.h"
#include "osl/misc/fixedCapacityVector.h"

osl::CArray<int16_t, 1488375> osl::eval::ml::PiecePairKing::table;

void osl::eval::ml::
PiecePairKing::setUp(const Weights &weights)
{
  for (size_t i=0; i<weights.dimension(); ++i)
    table[i] = weights.value(i);
}

osl::CArray<int,2> osl::eval::ml::
PiecePairKing::eval(const NumEffectState& state)
{
  CArray<int,2> ret;
  ret[BLACK] = evalOne<BLACK>(state);
  ret[WHITE] = evalOne<WHITE>(state);
  return ret;
}

template <osl::Player King>
int osl::eval::ml::
PiecePairKing::evalOne(const NumEffectState& state)
{
  FixedCapacityVector<Piece,38> pieces;
  if (state.template getKingPosition<King>().template positionForBlack<King>().y() < 7)
    return 0;

  PieceMask bitset = state.getOnBoardMask(King) & ~state.promotedPieces();
  bitset.clearBit<KING>();
  while (! bitset.none()) 
  {
    const Piece p = state.getPieceOf(bitset.takeOneBit());
    if (p.position().positionForBlack<King>().y() >= 5)
      pieces.push_back(p);
  }
  int sum = 0;
  bool flipx;
  const int index_king = indexKing(King, state.getKingPosition(King), flipx);
  for (size_t i=0; i<pieces.size(); ++i)
  {
    const unsigned int i0 = indexPiece(King, pieces[i].position(), pieces[i].ptype(), flipx);
    for (size_t j=i+1; j<pieces.size(); ++j)
    {
      const unsigned int i1 = indexPiece(King, pieces[j].position(), pieces[j].ptype(), flipx);
      const unsigned int index = composeIndex(index_king, i0, i1);
      sum += table[index];
    }
  }
  return (King == BLACK) ? sum : -sum;
}

template <osl::Player King>
int osl::eval::ml::
PiecePairKing::add(const NumEffectState& state, Position to, Ptype ptype)
{
  const Position king = state.getKingPosition(King);
  bool flipx;
  const int index_king = indexKing(King, king, flipx);
  const unsigned int i0 = indexPiece(King, to, ptype, flipx);
  int sum = 0;
  PieceMask bitset = state.getOnBoardMask(King) & ~state.promotedPieces();
  bitset.clearBit<KING>();
  while (! bitset.none()) 
  {
    const Piece p = state.getPieceOf(bitset.takeOneBit());
    if (p.position().positionForBlack(King).y() < 5)
      continue;
    const unsigned int i1 = indexPiece(King, p.position(), p.ptype(), flipx);
    const unsigned int index = composeIndex(index_king, i0, i1);
    sum += table[index];
  }
  sum -= table[composeIndex(index_king, i0, i0)];
  return (King == BLACK) ? sum : -sum;
}
template <osl::Player King>
int osl::eval::ml::
PiecePairKing::sub(const NumEffectState& state, Position from, Ptype ptype)
{
  const Position king = state.getKingPosition(King);
  bool flipx;
  const int index_king = indexKing(King, king, flipx);
  const unsigned int i0 = indexPiece(King, from, ptype, flipx);
  int sum = 0;
  PieceMask bitset = state.getOnBoardMask(King) & ~state.promotedPieces();
  bitset.clearBit<KING>();
  while (! bitset.none()) 
  {
    const Piece p = state.getPieceOf(bitset.takeOneBit());
    if (p.position().positionForBlack(King).y() < 5)
      continue;
    const unsigned int i1 = indexPiece(King, p.position(), p.ptype(), flipx);
    const unsigned int index = composeIndex(index_king, i0, i1);
    sum -= table[index];
  }
  return (King == BLACK) ? sum : -sum;
}
template <osl::Player King>
int osl::eval::ml::
PiecePairKing::addSub(const NumEffectState& state, Position to, Ptype ptype, Position from)
{
  const Position king = state.getKingPosition(King);
  bool flipx;
  const int index_king = indexKing(King, king, flipx);
  const unsigned int i0 = indexPiece(King, to, ptype, flipx);
  const unsigned int s0 = indexPiece(King, from, ptype, flipx);
  int sum = 0;
  PieceMask bitset = state.getOnBoardMask(King) & ~state.promotedPieces();
  bitset.clearBit<KING>();
  FixedCapacityVector<Piece,38> pieces;
  while (! bitset.none()) 
  {
    const Piece p = state.getPieceOf(bitset.takeOneBit());
    if (p.position().positionForBlack(King).y() < 5)
      continue;
    const unsigned int i1 = indexPiece(King, p.position(), p.ptype(), flipx);
    const unsigned int index = composeIndex(index_king, i0, i1);
    sum += table[index];
    const unsigned int sub_index = composeIndex(index_king, s0, i1);
    sum -= table[sub_index];
  }
  sum -= table[composeIndex(index_king, i0, i0)];
  sum += table[composeIndex(index_king, s0, i0)];
  return (King == BLACK) ? sum : -sum;
}

template <osl::Player P>
void osl::eval::ml::
PiecePairKing::evalWithUpdateBang(const NumEffectState& state, Move moved, CArray<int,2>& last_value)
{
  assert(P == moved.player());
  if (moved.isPass())
    return;
  const Player Opponent = PlayerTraits<P>::opponent;
  const Ptype captured = moved.capturePtype();
  bool adjust_capture = (captured != PTYPE_EMPTY)
    && ! isPromoted(captured)
    && moved.to().positionForBlack(alt(P)).y() >= 5;
  if (adjust_capture)
  {
    const Position roking = state.getKingPosition(alt(P)).positionForBlack(alt(P));
    adjust_capture = roking.y() >= 7;
  }
  if (moved.ptype() == KING)
  {
    last_value[P] = evalOne<P>(state);
    if (adjust_capture)
      last_value[alt(P)] += sub<Opponent>(state, moved.to(), captured);
    return;
  }
  const Position rking = state.getKingPosition(P).positionForBlack(P);
  if (rking.y() < 7) 
  {
    if (adjust_capture)
      last_value[alt(P)] += sub<Opponent>(state, moved.to(), captured);
    return;
  }
  const Position rto = moved.to().positionForBlack(P);
  if (moved.isDrop())
  {
    if (rto.y() >= 5)
      last_value[P] += add<P>(state, moved.to(), moved.ptype());
    return;
  }
  const Position rfrom = moved.from().positionForBlack(P);
  if (adjust_capture)
    last_value[alt(P)] += sub<Opponent>(state, moved.to(), captured);

  if (isPromoted(moved.oldPtype()))
    return;
  if (rfrom.y() < 5)
  {
    if (rto.y() >= 5 && ! isPromoted(moved.ptype()))
      last_value[P] += add<P>(state, moved.to(), moved.ptype());
    return;
  }
  if (rto.y() < 5 || isPromoted(moved.ptype()))
    last_value[P] += sub<P>(state, moved.from(), moved.oldPtype());
  else
    last_value[P] += addSub<P>(state, moved.to(), moved.ptype(), moved.from());
}

namespace osl
{
  namespace eval
  {
    namespace ml
    {
      template void PiecePairKing::evalWithUpdateBang<BLACK>(const NumEffectState&, Move, CArray<int,2>&);
      template void PiecePairKing::evalWithUpdateBang<WHITE>(const NumEffectState&, Move, CArray<int,2>&);
    }
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
