#include "osl/eval/experimental/pieceEval.h"

osl::misc::CArray<int, osl::PTYPEO_SIZE> osl::eval::experimental::PieceEval::table;

void osl::eval::experimental::
PieceEval::setUp(const Weights &weights)
{
  table.fill(0);
  // WHITE 0-15, BLACK 16-31
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i - PTYPEO_MIN] = weights.value(i);
    table[i] = -weights.value(i);
  }
}

int osl::eval::experimental::
PieceEval::eval(const NumEffectState &state) const
{
  int value = 0;
  for (int i = 0; i < Piece::SIZE; ++i)
  {
    const Piece piece = state.getPieceOf(i);
    value += table[piece.ptypeO() - PTYPEO_MIN];
  }
  return value;
}

int osl::eval::experimental::
PieceEval::evalWithUpdate(const NumEffectState &state, Move moved,
			  int last_value) const
{
  int value = last_value;
  if (moved.isPass() || moved.isDrop())
    return last_value;
  if (moved.isPromote())
  {
    value -= table[moved.oldPtypeO() - PTYPEO_MIN];
    value += table[moved.ptypeO() - PTYPEO_MIN];
  }
  Ptype captured = moved.capturePtype();
  if (captured != PTYPE_EMPTY)
  {
    value -= table[newPtypeO(alt(moved.player()), captured) - PTYPEO_MIN];
    value += table[newPtypeO(moved.player(), unpromote(captured)) - PTYPEO_MIN];
  }
  return value;
}

int osl::eval::experimental::
PieceEval::value(PtypeO ptypeO)
{
  return table[ptypeO - PTYPEO_MIN];
}
