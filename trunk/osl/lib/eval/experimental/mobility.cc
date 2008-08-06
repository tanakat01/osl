#include "osl/eval/experimental/mobility.h"
#include "osl/mobility/rookMobility.h"
#include "osl/mobility/bishopMobility.h"
#include "osl/mobility/lanceMobility.h"

template <bool Opening>
osl::misc::CArray<int, 9>
osl::eval::experimental::RookMobility<Opening>::rook_vertical_table;
template <bool Opening>
osl::misc::CArray<int, 9>
osl::eval::experimental::RookMobility<Opening>::rook_horizontal_table;
template <bool Opening>
osl::misc::CArray<int, 9>
osl::eval::experimental::RookMobility<Opening>::prook_vertical_table;
template <bool Opening>
osl::misc::CArray<int, 9>
osl::eval::experimental::RookMobility<Opening>::prook_horizontal_table;

template <bool Opening>
osl::misc::CArray<int, 18>
osl::eval::experimental::BishopMobility<Opening>::bishop_table;
template <bool Opening>
osl::misc::CArray<int, 18>
osl::eval::experimental::BishopMobility<Opening>::pbishop_table;

template <bool Opening>
osl::misc::CArray<int, 9>
osl::eval::experimental::LanceMobility<Opening>::lance_table;

template <bool Opening>
void osl::eval::experimental::
RookMobility<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < 9; ++i)
  {
    rook_vertical_table[i] = weights.value(i);
  }
  for (size_t i = 0; i < 9; ++i)
  {
    rook_horizontal_table[i] = weights.value(i + 9);
  }
  for (size_t i = 0; i < 9; ++i)
  {
    prook_vertical_table[i] = weights.value(i + 18);
  }
  for (size_t i = 0; i < 9; ++i)
  {
    prook_horizontal_table[i] = weights.value(i + 27);
  }
}

template <bool Opening>
int osl::eval::experimental::
RookMobility<Opening>::eval(const NumEffectState &state)
{
  int value = 0;
  for (int i = PtypeTraits<ROOK>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit;
       ++i)
  {
    const Piece rook = state.getPieceOf(i);
    if (rook.isOnBoardByOwner<BLACK>())
    {
      const int vertical = osl::mobility::RookMobility::countVerticalAll(
	rook.owner(), state, rook);
      const int horizontal = osl::mobility::RookMobility::countHorizontalAll(
	rook.owner(), state, rook);
      if (rook.isPromoted())
      {
	value += prook_vertical_table[vertical];
	value += prook_horizontal_table[horizontal];
      }
      else
      {
	value += rook_vertical_table[vertical];
	value += rook_horizontal_table[horizontal];
      }
    }
    else if (rook.isOnBoardByOwner<WHITE>())
    {
      const int vertical = osl::mobility::RookMobility::countVerticalAll(
	rook.owner(), state, rook);
      const int horizontal = osl::mobility::RookMobility::countHorizontalAll(
	rook.owner(), state, rook);
      if (rook.isPromoted())
      {
	value -= prook_vertical_table[vertical];
	value -= prook_horizontal_table[horizontal];
      }
      else
      {
	value -= rook_vertical_table[vertical];
	value -= rook_horizontal_table[horizontal];
      }
    }
  }

  return value;
}



template <bool Opening>
void osl::eval::experimental::
BishopMobility<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < 18; ++i)
  {
    bishop_table[i] = weights.value(i);
  }
  for (size_t i = 0; i < 18; ++i)
  {
    pbishop_table[i] = weights.value(i + 18);
  }
}

template <bool Opening>
int osl::eval::experimental::
BishopMobility<Opening>::eval(const NumEffectState &state)
{
  int value = 0;
  for (int i = PtypeTraits<BISHOP>::indexMin;
       i < PtypeTraits<BISHOP>::indexLimit;
       ++i)
  {
    const Piece bishop = state.getPieceOf(i);
    if (bishop.isOnBoardByOwner<BLACK>())
    {
      const int mobility = osl::mobility::BishopMobility::countAll(
	bishop.owner(), state, bishop);
      if (bishop.isPromoted())
      {
	value += pbishop_table[mobility];
      }
      else
      {
	value += bishop_table[mobility];
      }
    }
    else if (bishop.isOnBoardByOwner<WHITE>())
    {
      const int mobility = osl::mobility::BishopMobility::countAll(
	bishop.owner(), state, bishop);
      if (bishop.isPromoted())
      {
	value -= pbishop_table[mobility];
      }
      else
      {
	value -= bishop_table[mobility];
      }
    }
  }

  return value;
}


template <bool Opening>
void osl::eval::experimental::
LanceMobility<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < 9; ++i)
  {
    lance_table[i] = weights.value(i);
  }
}

template <bool Opening>
int osl::eval::experimental::
LanceMobility<Opening>::eval(const NumEffectState &state)
{
  int value = 0;
  for (int i = PtypeTraits<LANCE>::indexMin;
       i < PtypeTraits<LANCE>::indexLimit;
       ++i)
  {
    const Piece lance = state.getPieceOf(i);
    if (lance.isOnBoardByOwner<BLACK>() && !lance.isPromoted())
    {
      const int mobility = osl::mobility::LanceMobility::countAll(
	lance.owner(), state, lance);
      value += lance_table[mobility];
    }
    else if (lance.isOnBoardByOwner<WHITE>() && !lance.isPromoted())
    {
      const int mobility = osl::mobility::LanceMobility::countAll(
	lance.owner(), state, lance);
      value -= lance_table[mobility];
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
      template class RookMobility<true>;
      template class RookMobility<false>;
      template class BishopMobility<true>;
      template class BishopMobility<false>;
      template class LanceMobility<true>;
      template class LanceMobility<false>;
    }
  }
}
