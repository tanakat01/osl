#include "osl/pieceStand.h"
#include "osl/eval/experimental/pieceStand.h"

osl::misc::CArray<int, osl::PTYPE_SIZE>
osl::eval::experimental::SimplePieceStand::table;

void osl::eval::experimental::
SimplePieceStand::setUp(const Weights &weights)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[osl::PieceStand::order[i]] = weights.value(i);
  }
}

int osl::eval::experimental::
SimplePieceStand::eval(const NumEffectState &state) const
{
  int value = 0;
  for (size_t i = 0; i < osl::PieceStand::order.size(); ++i)
  {
    value += table[osl::PieceStand::order[i]] *
      (state.countPiecesOnStand(osl::BLACK, osl::PieceStand::order[i]) -
       state.countPiecesOnStand(osl::WHITE, osl::PieceStand::order[i]));
  }
  return value;
}

int osl::eval::experimental::
SimplePieceStand::evalWithUpdate(const NumEffectState &state,
				 Move moved, int last_value) const
{
  if (moved.isPass())
    return last_value;
  int value = last_value;
  osl::Ptype captured = moved.capturePtype();
  if (moved.isDrop())
  {
    if (moved.player() == BLACK)
      value -= table[moved.ptype()];
    else
      value += table[moved.ptype()];
  }
  else if (captured != PTYPE_EMPTY)
  {
    if (moved.player() == BLACK)
      value += table[unpromote(captured)];
    else
      value -= table[unpromote(captured)];
  }
  return value;
}


template <bool Opening>
osl::misc::CArray<int, osl::Piece::SIZE>
osl::eval::experimental::PieceStand<Opening>::table;

template <bool Opening>
void osl::eval::experimental::
PieceStand<Opening>::setUp(const Weights &weights)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
int osl::eval::experimental::PieceStand<Opening>::evalWithUpdate(
  const osl::state::NumEffectState &state, osl::Move moved,
  int last_value)
{
  osl::Ptype captured = moved.capturePtype();
  if (moved.isDrop())
  {
    const int count =
      state.countPiecesOnStand(moved.player(), moved.ptype()) + 1;
    const int value =
      table[Ptype_Table.getIndexMin(moved.ptype()) + count - 1];
    return last_value - (moved.player() == BLACK ? value : -value);
  }
  else if (captured != PTYPE_EMPTY)
  {
    Ptype ptype = unpromote(captured);
    const int count = state.countPiecesOnStand(moved.player(), ptype);
    const int value = table[(Ptype_Table.getIndexMin(ptype) + count - 1)];
    return last_value + (moved.player() == BLACK ? value : -value);
  }
  else
    return last_value;
}

template <bool Opening>
int osl::eval::experimental::PieceStand<Opening>::eval(
  const osl::state::NumEffectState &state)
{
  int result = 0;
  for (size_t i = 0; i < osl::PieceStand::order.size(); ++i)
  {
    const Ptype ptype = osl::PieceStand::order[i];
    const int black_count =
      state.countPiecesOnStand(osl::BLACK, osl::PieceStand::order[i]);
    const int white_count =
      state.countPiecesOnStand(osl::WHITE, osl::PieceStand::order[i]);
    for (int j = 0; j < black_count; ++j)
    {
      result += table[Ptype_Table.getIndexMin(ptype) + j];
    }
    for (int j = 0; j < white_count; ++j)
    {
      result -= table[Ptype_Table.getIndexMin(ptype) + j];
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
      template class PieceStand<true>;
      template class PieceStand<false>;
    }
  }
}
