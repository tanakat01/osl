#include "osl/eval/experimental/mobility.h"
#include "osl/mobility/rookMobility.h"
#include "osl/mobility/bishopMobility.h"
#include "osl/mobility/lanceMobility.h"

osl::misc::CArray<int, 9>
osl::eval::experimental::RookMobility::rook_vertical_table;
osl::misc::CArray<int, 9>
osl::eval::experimental::RookMobility::rook_horizontal_table;
osl::misc::CArray<int, 9>
osl::eval::experimental::RookMobility::prook_vertical_table;
osl::misc::CArray<int, 9>
osl::eval::experimental::RookMobility::prook_horizontal_table;

osl::misc::CArray<int, 18>
osl::eval::experimental::BishopMobility::bishop_table;
osl::misc::CArray<int, 18>
osl::eval::experimental::BishopMobility::pbishop_table;

osl::misc::CArray<int, 9>
osl::eval::experimental::LanceMobility::lance_table;

void osl::eval::experimental::
RookMobility::setUp(const Weights &weights)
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

int osl::eval::experimental::
RookMobility::eval(const NumEffectState &state) const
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



void osl::eval::experimental::
BishopMobility::setUp(const Weights &weights)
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

int osl::eval::experimental::
BishopMobility::eval(const NumEffectState &state) const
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


void osl::eval::experimental::
LanceMobility::setUp(const Weights &weights)
{
  for (size_t i = 0; i < 9; ++i)
  {
    lance_table[i] = weights.value(i);
  }
}

int osl::eval::experimental::
LanceMobility::eval(const NumEffectState &state) const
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
