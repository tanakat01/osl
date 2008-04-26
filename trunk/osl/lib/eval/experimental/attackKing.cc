/* attackKing.cc
 */
#include "osl/eval/experimental/attackKing.h"

int osl::eval::experimental::
AttackKing::pieceValue(const NumEffectState& state, Piece p, const Weights& values)
{
  if (p.position().isPieceStand() || p.ptype() == KING)
    return 0;
  const int index = AttackKing::index(state.getKingPiece(alt(p.owner())), p);
  return weight(p.owner(), index, values);
}

int osl::eval::experimental::
AttackKing::eval(const NumEffectState& state, const Weights& values)
{
  int result = 0;
  Piece black = state.getKingPiece(BLACK);
  Piece white = state.getKingPiece(WHITE);
#if 0
  for (int i=0; i<Piece::SIZE; ++i) {
    Piece p = state.getPieceOf(i);
    if (p.position().isPieceStand() || p.ptype() == KING)
      continue;
    const int index = AttackKing::index(p.owner() == BLACK ? white : black, p);
    result += weight(p.owner(), index, values);
  }
#endif
  for (int x=
  
  return result;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
