/* attackDefense.cc
 */
#include "osl/eval/endgame/attackDefense.h"
#include "osl/container/pieceValues.h"

void osl::eval::endgame::
AttackDefense::setValues(const SimpleState& state, PieceValues& values)
{
  values.fill(0);
  // 速度は無視
  const Piece king_black = state.getKingPiece(BLACK);
  const Piece king_white = state.getKingPiece(WHITE);
  
  for (int i=0; i<Piece::SIZE; i++) {
    const Piece target = state.getPieceOf(i);
    values[i] = valueOf(king_black, king_white, target);
  }
}

osl::eval::endgame::
AttackDefense::AttackDefense(const SimpleState& state)
  : current_value(0)
{
  const Piece king_black = state.getKingPiece(BLACK);
  const Piece king_white = state.getKingPiece(WHITE);
  for (int i=0; i<Piece::SIZE; i++) {
    const Piece target = state.getPieceOf(i);
    current_value += valueOf(king_black, king_white, target);
  }
}

void osl::eval::endgame::
AttackDefense::updateKingMove(const SimpleState& state, 
			      Position from, Position to)
{
  current_value = 0;
  
  const Piece old_king = state.getPieceOnBoard(from);
  const Player player = old_king.owner();
  assert(old_king.ptype() == KING);
  const Piece new_king = Piece::makeKing(player, to);
  
  const Piece king_black
    = (player == BLACK) ? new_king : state.getKingPiece(BLACK);
  const Piece king_white
    = (player == WHITE) ? new_king : state.getKingPiece(WHITE);

  for (int i=0; i<Piece::SIZE; i++) {
    const Piece target = state.getPieceOf(i);
    if (target == old_king)
      current_value += valueOf(king_black, king_white, new_king);
    else
      current_value += valueOf(king_black, king_white, target);
  }
}

void osl::eval::endgame::
AttackDefense::updateKingMove(const SimpleState& state, 
			      Position from, Position to, Piece captured)
{
  current_value = 0;

  const Piece old_king = state.getPieceOnBoard(from);
  const Player player = old_king.owner();
  assert(old_king.ptype() == KING);
  const Piece new_king = Piece::makeKing(player, to);
  
  const Piece king_black
    = (player == BLACK) ? new_king : state.getKingPiece(BLACK);
  const Piece king_white
    = (player == WHITE) ? new_king : state.getKingPiece(WHITE);

  for (int i=0; i<Piece::SIZE; i++) {
    const Piece target = state.getPieceOf(i);
    if (target == old_king)
      current_value += valueOf(king_black, king_white, new_king);
    else if (target != captured)
      current_value += valueOf(king_black, king_white, target);
  }
  current_value += valueOf(king_black, king_white, captured.captured());
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
