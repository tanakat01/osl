#include "osl/eval/experimental/pin.h"
using osl::MultiInt;

osl::misc::CArray<int, osl::PTYPE_SIZE>
osl::eval::experimental::SimplePin::table;

osl::misc::CArray2d<MultiInt, osl::PTYPE_SIZE, 17 * 9>
osl::eval::experimental::Pin::table;

void osl::eval::experimental::
SimplePin::setUp(const Weights &weights)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

int osl::eval::experimental::
SimplePin::eval(const NumEffectState &state,
		PieceMask black_mask, PieceMask white_mask) const
{
  int value = 0;
  while (black_mask.any())
  {
    const osl::Piece piece = state.getPieceOf(black_mask.takeOneBit());
    value += table[piece.ptype()];
  }
  while (white_mask.any())
  {
    const osl::Piece piece = state.getPieceOf(white_mask.takeOneBit());
    value -= table[piece.ptype()];
  }
  return value;
}



void osl::eval::experimental::
Pin::setUp(const Weights &weights,int stage)
{
  for (int i = PTYPE_PIECE_MIN; i <= PTYPE_MAX; ++i)
  {
    for (int y = 0; y <= 16; ++y)
    {
      for (int x = 0; x <= 8; ++x)
      {
	const int distance = x * 17 + y;
	table[i][distance][stage] =
	  weights.value((i - PTYPE_PIECE_MIN) * 17 * 9 + distance);
      }
    }
  }
}

MultiInt osl::eval::experimental::
Pin::eval(const NumEffectState &state,
	  PieceMask black_mask, PieceMask white_mask)
{
  MultiInt value;
  const Position black_king = state.getKingPosition<BLACK>();
  const Position white_king = state.getKingPosition<WHITE>();
  while (black_mask.any())
  {
    const osl::Piece piece = state.getPieceOf(black_mask.takeOneBit());
    value += table[piece.ptype()][index(black_king, piece)];
  }
  while (white_mask.any())
  {
    const osl::Piece piece = state.getPieceOf(white_mask.takeOneBit());
    value -= table[piece.ptype()][index(white_king, piece)];
  }
  return value;
}

osl::misc::CArray<MultiInt, 80>
osl::eval::experimental::PinPtypeAll::table;
osl::misc::CArray<MultiInt, 560>
osl::eval::experimental::PinPtypeAll::distance_table;

void osl::eval::experimental::
PinPtype::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    for (int s=0; s<NStages; ++s)
      table[i][s] = weights.value(i + ONE_DIM*s);
  }
}

void osl::eval::experimental::
PinPtypeDistance::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    for (int s=0; s<NStages; ++s)
      distance_table[i][s] = weights.value(i + ONE_DIM*s);
  }
}

template <osl::Player Defense>
osl::MultiInt osl::eval::experimental::
PinPtypeAll::evalOne(const NumEffectState &state)
{
  MultiInt result;
  const Position king = state.getKingPosition<Defense>();
  osl::container::PieceMask pin_mask = state.pin(Defense);
  while (pin_mask.any())
  {
    const Piece piece = state.getPieceOf(pin_mask.takeOneBit());
    if (!state.hasEffectBy<Defense>(piece.position()))
      continue;
    if (king.y() == piece.position().y()) // rook h
    {
      result +=
	(distance_table[(piece.ptype() + PTYPE_SIZE * 1) * 7 +
			std::abs(king.x() - piece.position().x()) - 1] +
	 table[(piece.ptype() + PTYPE_SIZE * 1)]);
    }
    else if (king.x() == piece.position().x())
    {
      if (state.hasEffectByPtypeStrict<LANCE>(PlayerTraits<Defense>::opponent,
					      piece.position())) // lance
      {
	result +=
	  (distance_table[(piece.ptype() + PTYPE_SIZE * 4) * 7 +
			  std::abs(king.y() - piece.position().y()) - 1] +
	   table[piece.ptype() + PTYPE_SIZE * 4]);
      }
      else // rook v
      {
	result +=
	  (distance_table[(piece.ptype() + PTYPE_SIZE * 0) * 7 +
			  std::abs(king.y() - piece.position().y()) - 1] +
	   table[piece.ptype() + PTYPE_SIZE * 0]);
      }
    }
    else // bishop
    {
      if ((Defense == BLACK && piece.position().y() < king.y()) ||
	  (Defense == WHITE && piece.position().y() > king.y())) // u
      {
	result +=
	  (distance_table[(piece.ptype() + PTYPE_SIZE * 2) * 7 +
			  std::abs(king.x() - piece.position().x()) - 1] +
	   table[piece.ptype() + PTYPE_SIZE * 2]);
      }
      else
      {
	result +=
	  (distance_table[(piece.ptype() + PTYPE_SIZE * 3) * 7 +
			  std::abs(king.x() - piece.position().x()) - 1] +
	   table[piece.ptype() + PTYPE_SIZE * 3]);
      }
    }
  }
  return result;
}

osl::MultiInt osl::eval::experimental::
PinPtypeAll::eval(const NumEffectState &state)
{
  return evalOne<BLACK>(state) - evalOne<WHITE>(state);
}
