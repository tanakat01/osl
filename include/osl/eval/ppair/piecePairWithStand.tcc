/* piecePairWithStand.tcc
 */
#ifndef EVAL_PPAIR_PIECEPAIRWITHSTAND_TCC
#define EVAL_PPAIR_PIECEPAIRWITHSTAND_TCC

#include "osl/eval/ppair/piecePairWithStand.h"
#include "osl/container/pieceValues.h"

template <class Table>
void osl::eval::ppair::PiecePairWithStand<Table>::
setValues(const SimpleState& state, container::PieceValues& values)
{
  base_t::setValues(state, values);
  // 速度は無視
  for (int i=0; i<Piece::SIZE; i++) 
  {
    const Piece piece = state.getPieceOf(i);
    if (piece.isOnBoard())
      continue;
    values[i] += Ptype_Eval_Table.value(piece.ptypeO());
  }
}


#endif /* EVAL_PPAIR_PIECEPAIRWITHSTAND_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
