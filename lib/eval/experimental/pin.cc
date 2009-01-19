#include "osl/eval/experimental/pin.h"

osl::misc::CArray<int, osl::PTYPE_SIZE>
osl::eval::experimental::SimplePin::table;
template <int Stage>
osl::misc::CArray2d<int, osl::PTYPE_SIZE, 17 * 9>
osl::eval::experimental::Pin<Stage>::table;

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


template <int Stage>
void osl::eval::experimental::
Pin<Stage>::setUp(const Weights &weights)
{
  table.fill(0);
  for (int i = PTYPE_PIECE_MIN; i <= PTYPE_MAX; ++i)
  {
    for (int y = 0; y <= 16; ++y)
    {
      for (int x = 0; x <= 8; ++x)
      {
	const int distance = x * 17 + y;
	table[i][distance] =
	  weights.value((i - PTYPE_PIECE_MIN) * 17 * 9 + distance);
      }
    }
  }
}

template <int Stage>
int osl::eval::experimental::
Pin<Stage>::eval(const NumEffectState &state,
	  PieceMask black_mask, PieceMask white_mask)
{
  int value = 0;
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

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template class Pin<0>;
      template class Pin<1>;
      template class Pin<2>;
    }
  }
}  
