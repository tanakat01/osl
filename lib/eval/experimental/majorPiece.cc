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


template <bool Opening>
int osl::eval::experimental::RookPawn<Opening>::weight;

template <bool Opening>
void osl::eval::experimental::
RookPawn<Opening>::setUp(const Weights &weights)
{
  weight = weights.value(0);
}

template <bool Opening>
int osl::eval::experimental::RookPawn<Opening>::eval(const NumEffectState &state)
{
  int result = 0;
  for (int i = PtypeTraits<ROOK>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit;
       ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if (piece.isOnBoard() && !piece.position().canPromote(piece.owner()) &&
	!state.isPawnMaskSet(piece.owner(), piece.position().x()))
    {
      if (piece.owner() == BLACK)
	result += weight;
      else
	result -= weight;
    }
  }
  return result;
}


osl::misc::CArray<int, 180> osl::eval::experimental::RookPawnY::opening_table;
osl::misc::CArray<int, 180> osl::eval::experimental::RookPawnY::ending_table;

void osl::eval::experimental::
RookPawnY::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    opening_table[i] = weights.value(i);
    ending_table[i] = weights.value(i + ONE_DIM);
  }
}

osl::misc::CArray<int, 2> osl::eval::experimental::
RookPawnY::eval(const NumEffectState &state,
		const CArray2d<int, 2, 9> &pawns)
{
  CArray<int, 2> result;
  result.fill(0);
  for (int i = PtypeTraits<ROOK>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit;
       ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if (piece.isOnBoard())
    {
      if (piece.owner() == BLACK)
      {
	result[0] +=
	  opening_table[index(piece, pawns[PlayerTraits<BLACK>::index][piece.position().x() - 1])];
	result[1] +=
	  ending_table[index(piece, pawns[PlayerTraits<BLACK>::index][piece.position().x() - 1])];
      }
      else
      {
	int y = pawns[PlayerTraits<WHITE>::index][piece.position().x() - 1];
	if (y != 0)
	  y = 10 - y;
	result[0] -= opening_table[index(piece, y)];
	result[1] -= ending_table[index(piece, y)];
      }
    }
  }
  return result;
}


template <bool Opening>
int osl::eval::experimental::AllMajor<Opening>::weight;

template <bool Opening>
void osl::eval::experimental::
AllMajor<Opening>::setUp(const Weights &weights)
{
  weight = weights.value(0);
}


template <bool Opening>
osl::misc::CArray<int, 32> osl::eval::experimental::MajorGoldSilverAttacked<Opening>::table;

template <bool Opening>
void osl::eval::experimental::
MajorGoldSilverAttacked<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
int osl::eval::experimental::
MajorGoldSilverAttacked<Opening>::index(
  const NumEffectState &state, Piece piece)
{
  return piece.ptype() + (state.getTurn() == piece.owner() ? 0 : PTYPE_SIZE);
}

template <bool Opening>
template <osl::Ptype PTYPE>
int osl::eval::experimental::
MajorGoldSilverAttacked<Opening>::evalOne(const NumEffectState &state)
{
  int result = 0;
  for (int i = PtypeTraits<PTYPE>::indexMin;
       i < PtypeTraits<PTYPE>::indexLimit;
       ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if (piece.isOnBoard() &&
	state.hasEffectBy(alt(piece.owner()), piece.position()))
    {
      const int weight = table[index(state, piece)];
      if (piece.owner() == BLACK)
	result += weight;
      else
	result -= weight;
    }
  }
  return result;
}

template <bool Opening>
int osl::eval::experimental::
MajorGoldSilverAttacked<Opening>::eval(const NumEffectState &state)
{
  int result = 0;
  result += evalOne<ROOK>(state);
  result += evalOne<BISHOP>(state);
  result += evalOne<GOLD>(state);
  result += evalOne<SILVER>(state);

  return result;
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
      template class RookPawn<true>;
      template class RookPawn<false>;
      template class AllMajor<true>;
      template class AllMajor<false>;
      template class MajorGoldSilverAttacked<true>;
      template class MajorGoldSilverAttacked<false>;
    }
  }
}
