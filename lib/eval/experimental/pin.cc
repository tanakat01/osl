#include "osl/eval/experimental/pin.h"

osl::misc::CArray<int, osl::PTYPE_SIZE> osl::eval::experimental::Pin::table;

void osl::eval::experimental::
Pin::setUp(const Weights &weights)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

int osl::eval::experimental::
Pin::eval(const NumEffectState &state,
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
