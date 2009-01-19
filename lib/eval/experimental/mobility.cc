#include "osl/eval/experimental/mobility.h"
#include "osl/mobility/rookMobility.h"
#include "osl/mobility/bishopMobility.h"
#include "osl/mobility/lanceMobility.h"

template <int Stage>
osl::misc::CArray<int, 9>
osl::eval::experimental::RookMobility<Stage>::rook_vertical_table;
template <int Stage>
osl::misc::CArray<int, 9>
osl::eval::experimental::RookMobility<Stage>::rook_horizontal_table;
template <int Stage>
osl::misc::CArray<int, 9>
osl::eval::experimental::RookMobility<Stage>::prook_vertical_table;
template <int Stage>
osl::misc::CArray<int, 9>
osl::eval::experimental::RookMobility<Stage>::prook_horizontal_table;

template <int Stage>
osl::misc::CArray<int, 18>
osl::eval::experimental::BishopMobility<Stage>::bishop_table;
template <int Stage>
osl::misc::CArray<int, 18>
osl::eval::experimental::BishopMobility<Stage>::pbishop_table;

template <int Stage>
osl::misc::CArray<int, 9>
osl::eval::experimental::LanceMobility<Stage>::lance_table;

template <int Stage>
void osl::eval::experimental::
RookMobility<Stage>::setUp(const Weights &weights)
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

template <int Sign> inline
void osl::eval::experimental::
RookMobilityAll::adjust(bool promoted, int vertical, int horizontal, CArray<int,EvalStages>& value)
{
  if (promoted)
  {
    value[0] += Sign*RookMobility<0>::prook_vertical_table[vertical];
    value[0] += Sign*RookMobility<0>::prook_horizontal_table[horizontal];
#ifdef ADD_MIDEVAL
    value[1] += Sign*RookMobility<1>::prook_vertical_table[vertical];
    value[1] += Sign*RookMobility<1>::prook_horizontal_table[horizontal];
#endif
    value[EndgameIndex] += Sign*RookMobility<2>::prook_vertical_table[vertical];
    value[EndgameIndex] += Sign*RookMobility<2>::prook_horizontal_table[horizontal];
  }
  else
  {
    value[0] += Sign*RookMobility<0>::rook_vertical_table[vertical];
    value[0] += Sign*RookMobility<0>::rook_horizontal_table[horizontal];
#ifdef ADD_MIDEVAL
    value[1] += Sign*RookMobility<1>::rook_vertical_table[vertical];
    value[1] += Sign*RookMobility<1>::rook_horizontal_table[horizontal];
#endif
    value[EndgameIndex] += Sign*RookMobility<2>::rook_vertical_table[vertical];
    value[EndgameIndex] += Sign*RookMobility<2>::rook_horizontal_table[horizontal];
  }
}

void osl::eval::experimental::
RookMobilityAll::eval(const NumEffectState& state, CArray<int,EvalStages>& out)
{
  out.fill(0);
  for (int i = PtypeTraits<ROOK>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit;
       ++i)
  {
    const Piece rook = state.getPieceOf(i);
    if (! rook.isOnBoard())
      continue;
    if (rook.owner() == BLACK)
    {
      const int vertical = osl::mobility::RookMobility::countVerticalAll(
	BLACK, state, rook);
      const int horizontal = osl::mobility::RookMobility::countHorizontalAll(
	BLACK, state, rook);
      adjust<1>(rook.isPromoted(), vertical, horizontal, out);
    }
    else
    {
      const int vertical = osl::mobility::RookMobility::countVerticalAll(
	WHITE, state, rook);
      const int horizontal = osl::mobility::RookMobility::countHorizontalAll(
	WHITE, state, rook);
      adjust<-1>(rook.isPromoted(), vertical, horizontal, out);
    }
  }
}




template <int Stage>
void osl::eval::experimental::
BishopMobility<Stage>::setUp(const Weights &weights)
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

template <int Sign> inline
void osl::eval::experimental::
BishopMobilityAll::adjust(bool promoted, int mobility, CArray<int,EvalStages>& value)
{
  if (promoted)
  {
    value[0] += Sign*BishopMobility<0>::pbishop_table[mobility];
#ifdef ADD_MIDEVAL
    value[1] += Sign*BishopMobility<1>::pbishop_table[mobility];
#endif
    value[EndgameIndex] += Sign*BishopMobility<2>::pbishop_table[mobility];
  }
  else
  {
    value[0] += Sign*BishopMobility<0>::bishop_table[mobility];
#ifdef ADD_MIDEVAL
    value[1] += Sign*BishopMobility<1>::bishop_table[mobility];
#endif
    value[EndgameIndex] += Sign*BishopMobility<2>::bishop_table[mobility];
  }
}
void osl::eval::experimental::
BishopMobilityAll::eval(const NumEffectState& state, CArray<int,EvalStages>& out)
{
  out.fill(0);
  for (int i = PtypeTraits<BISHOP>::indexMin;
       i < PtypeTraits<BISHOP>::indexLimit;
       ++i)
  {
    const Piece bishop = state.getPieceOf(i);
    if (! bishop.isOnBoard())
      continue;
    if (bishop.owner() == BLACK)
    {
      const int mobility = mobility::BishopMobility::countAll(BLACK, state, bishop);
      adjust<1>(bishop.isPromoted(), mobility, out);
    }
    else
    {
      const int mobility = mobility::BishopMobility::countAll(WHITE, state, bishop);
      adjust<-1>(bishop.isPromoted(), mobility, out);
    }
  }
}


template <int Stage>
void osl::eval::experimental::
LanceMobility<Stage>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < 9; ++i)
  {
    lance_table[i] = weights.value(i);
  }
}

template <int Sign> inline
void osl::eval::experimental::
LanceMobilityAll::adjust(int mobility, CArray<int,EvalStages>& value)
{
  value[0] += Sign*LanceMobility<0>::lance_table[mobility];
#ifdef ADD_MIDEVAL
  value[1] += Sign*LanceMobility<1>::lance_table[mobility];
#endif
  value[EndgameIndex] += Sign*LanceMobility<2>::lance_table[mobility];
}

void osl::eval::experimental::
LanceMobilityAll::eval(const NumEffectState &state, CArray<int,EvalStages>& out)
{
  out.fill(0);
  for (int i = PtypeTraits<LANCE>::indexMin;
       i < PtypeTraits<LANCE>::indexLimit;
       ++i)
  {
    const Piece lance = state.getPieceOf(i);
    if (! lance.isOnBoard() || lance.isPromoted())
      continue;
    if (lance.owner() == BLACK)
    {
      const int mobility = osl::mobility::LanceMobility::countAll(
	BLACK, state, lance);
      adjust<1>(mobility, out);
    }
    else
    {
      const int mobility = osl::mobility::LanceMobility::countAll(
	WHITE, state, lance);
      adjust<-1>(mobility, out);
    }
  }
}

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template class RookMobility<0>;
      template class RookMobility<1>;
      template class RookMobility<2>;
      template class BishopMobility<0>;
      template class BishopMobility<1>;
      template class BishopMobility<2>;
      template class LanceMobility<0>;
      template class LanceMobility<1>;
      template class LanceMobility<2>;
    }
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
