#include "osl/eval/experimental/majorPiece.h"

template <bool Opening, osl::Ptype MajorBasic>
osl::misc::CArray<int, 18>
osl::eval::experimental::MajorY<Opening, MajorBasic>::table;

template <bool Opening, osl::Ptype MajorBasic>
void osl::eval::experimental::
MajorY<Opening, MajorBasic>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <bool Opening, osl::Ptype MajorBasic>
int osl::eval::experimental::
MajorY<Opening, MajorBasic>::index(Piece piece)
{
  return ((piece.owner() == BLACK) ? (piece.position().y() - 1) :
	  (9 - piece.position().y())) + (piece.isPromoted() ? 9 : 0);
}

template <bool Opening, osl::Ptype MajorBasic>
int osl::eval::experimental::
MajorY<Opening, MajorBasic>::eval(const NumEffectState &state)
{
  int value = 0;
  for (int i = PtypeTraits<MajorBasic>::indexMin;
       i < PtypeTraits<MajorBasic>::indexLimit;
       ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if (piece.isOnBoard())
    {
      if (piece.owner() == BLACK)
	value += table[index(piece)];
      else
	value -= table[index(piece)];
    }
  }
  return value;
}

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template class MajorY<true, ROOK>;
      template class MajorY<false, ROOK>;
      template class MajorY<true, BISHOP>;
      template class MajorY<false, BISHOP>;
    }
  }
}
