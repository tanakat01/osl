#include "osl/eval/experimental/minorPiece.h"

template <bool Opening>
osl::misc::CArray<int, 9>
osl::eval::experimental::PawnDrop<Opening>::attack_table;
template <bool Opening>
osl::misc::CArray<int, 9>
osl::eval::experimental::PawnDrop<Opening>::defense_table;

template <bool Opening>
void osl::eval::experimental::PawnDrop<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    attack_table[i] = weights.value(i);
    defense_table[i] = weights.value(i+ONE_DIM);
  }
}

template <bool Opening>
int osl::eval::experimental::PawnDrop<Opening>::eval(
  const NumEffectState &state)
{
  int result = 0;
  const Position black_king = state.getKingPosition<BLACK>();
  const Position white_king = state.getKingPosition<WHITE>();
  for (int x = 1; x <= 9; ++x)
  {
    if (!state.isPawnMaskSet<BLACK>(x))
    {
      result += attack_table[std::abs(x - black_king.x())];
      result += defense_table[std::abs(x - white_king.x())];
    }
    if (!state.isPawnMaskSet<WHITE>(x))
    {
      result -= attack_table[std::abs(x - white_king.x())];
      result -= defense_table[std::abs(x - black_king.x())];
    }
  }
  return result;
}

template <bool Opening>
int osl::eval::experimental::PawnDrop<Opening>::evalWithUpdate(
  const NumEffectState &state, Move moved,
  int last_value)
{
  if (moved.ptype() == KING)
  {
    return eval(state);
  }

  int result = last_value;
  const Position black_king = state.getKingPosition<BLACK>();
  const Position white_king = state.getKingPosition<WHITE>();
  if (moved.isDrop() && moved.ptype() == PAWN)
  {
    if (moved.player() == BLACK)
    {
      result -= attack_table[std::abs(moved.to().x() - black_king.x())];
      result -= defense_table[std::abs(moved.to().x() - white_king.x())];
    }
    else
    {
      result += attack_table[std::abs(moved.to().x() - white_king.x())];
      result += defense_table[std::abs(moved.to().x() - black_king.x())];
    }
  }

  if (moved.isPromote() && moved.ptype() == PPAWN)
  {
    if (moved.player() == BLACK)
    {
      result += attack_table[std::abs(moved.to().x() - black_king.x())];
      result += defense_table[std::abs(moved.to().x() - white_king.x())];
    }
    else
    {
      result -= attack_table[std::abs(moved.to().x() - white_king.x())];
      result -= defense_table[std::abs(moved.to().x() - black_king.x())];
    }
  }

  Ptype captured = moved.capturePtype();
  if (captured == PAWN)
  {
    if (moved.player() == BLACK)
    {
      result -= attack_table[std::abs(moved.to().x() - white_king.x())];
      result -= defense_table[std::abs(moved.to().x() - black_king.x())];
    }
    else
    {
      return eval(state);
      result += attack_table[std::abs(moved.to().x() - black_king.x())];
      result += defense_table[std::abs(moved.to().x() - white_king.x())];
    }
  }
  return result;
}

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template class PawnDrop<true>;
      template class PawnDrop<false>;
    }
  }
}
