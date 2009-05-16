#include "osl/eval/experimental/pieceEval.h"
#include "osl/eval/pieceEval.h"

osl::misc::CArray<int, osl::PTYPEO_SIZE> osl::eval::experimental::PieceEval::table;

void osl::eval::experimental::
PieceEval::setUp(const Weights &weights)
{
  table.fill(0);
  // WHITE 0-15, BLACK 16-31
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i - (size_t)PTYPEO_MIN] = weights.value(i);
    table[i] = -weights.value(i);
  }
  table[newPtypeO(BLACK,KING)-PTYPEO_MIN] = osl::eval::Ptype_Eval_Table.value(KING);
  table[newPtypeO(WHITE,KING)-PTYPEO_MIN] = -osl::eval::Ptype_Eval_Table.value(KING);
}

int osl::eval::experimental::
PieceEval::eval(const NumEffectState &state)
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
PieceEval::value(PtypeO ptypeO)
{
  return table[ptypeO - PTYPEO_MIN];
}
