/* defenseKing.cc
 */
#include "osl/eval/experimental/defenseKing.h"

int osl::eval::experimental::
DefenseKing::pieceValue(const NumEffectState& state, Piece p, const Weights& values) const
{
  if (p.position().isPieceStand() || p.ptype() == KING)
    return 0;
  return weight(p.owner(), index(state.getKingPiece(p.owner()), p), values);
}

int osl::eval::experimental::
DefenseKing::eval(const NumEffectState& state, const Weights& values) const
{
  int result = 0;
  Piece black = state.getKingPiece(BLACK);
  Piece white = state.getKingPiece(WHITE);
  for (int i=0; i<Piece::SIZE; ++i) {
    Piece p = state.getPieceOf(i);
    if (p.position().isPieceStand() || p.ptype() == KING)
      continue;
    if (p.owner() == BLACK) {
      result += values.value(index(black, p));
    } else {
      result -= values.value(index(white, p));
    }
  }
  return result;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
