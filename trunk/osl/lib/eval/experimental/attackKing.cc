/* attackKing.cc
 */
#include "osl/eval/experimental/attackKing.h"

int osl::eval::experimental::
AttackKing::pieceValue(const NumEffectState& state, Piece p, const Weights& values) const
{
  if (p.position().isPieceStand() || p.ptype() == KING)
    return 0;
  const int index = this->index(state.getKingPiece(alt(p.owner())), p);
  return weight(p.owner(), index, values);
}

int osl::eval::experimental::
AttackKing::eval(const NumEffectState& state, const Weights& values) const
{
  int result = 0;
  Piece black = state.getKingPiece(BLACK);
  Piece white = state.getKingPiece(WHITE);
  for (int i=0; i<Piece::SIZE; ++i) {
    Piece p = state.getPieceOf(i);
    if (p.position().isPieceStand() || p.ptype() == KING)
      continue;
    const int index = this->index(p.owner() == BLACK ? white : black, p);
    result += weight(p.owner(), index, values);
  }
  return result;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
