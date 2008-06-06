#include "osl/pieceStand.h"
#include "osl/eval/experimental/pieceStand.h"

osl::misc::CArray<int, osl::PTYPE_SIZE> osl::eval::experimental::PieceStand::table;

void osl::eval::experimental::
PieceStand::setUp(const Weights &weights)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[osl::PieceStand::order[i]] = weights.value(i);
  }
}

int osl::eval::experimental::
PieceStand::eval(const NumEffectState &state) const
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
PieceStand::evalWithUpdate(const NumEffectState &state,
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
