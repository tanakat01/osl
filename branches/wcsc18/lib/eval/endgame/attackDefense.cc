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
{
  values.fill(0);
  const Piece king_black = state.getKingPiece(BLACK);
  const Piece king_white = state.getKingPiece(WHITE);
  for (int i=0; i<Piece::SIZE; i++) {
    const Piece target = state.getPieceOf(i);
    addValue(king_black, king_white, target);
  }
}

void osl::eval::endgame::
AttackDefense::update(const SimpleState& new_state, Move last_move)
{
  if (last_move.isPass())
    return;

  const Piece black_king = new_state.getKingPiece<BLACK>();
  const Piece white_king = new_state.getKingPiece<WHITE>();
  const Position to = last_move.to();
  const Player player = new_state.getTurn();

  if (last_move.isDrop()) {
    assert(last_move.ptype() != KING);
    const int inc = valueOf(black_king, white_king, last_move.ptypeO(), to);
    const int dec = valueOf(black_king, white_king, last_move.ptypeO(), 
			    Position::STAND());
    addValue(player, inc - dec);
    return;
  }
  const Position from = last_move.from();

  if (last_move.ptype() != KING) {
    const int inc = valueOf(black_king, white_king, 
			    last_move.ptypeO(), to);
    const int dec = valueOf(black_king, white_king, 
			    last_move.oldPtypeO(), from);
    addValue(player, inc - dec);

    if (last_move.capturePtype() != PTYPE_EMPTY) {
      const int inc_capture
	= valueOf(black_king, white_king, captured(last_move.capturePtypeO()), 
		  Position::STAND());
      const int dec_capture
	= valueOf(black_king, white_king, last_move.capturePtypeO(), to);
      addValue(player, inc_capture);
      addValue(alt(player), -dec_capture);
    }
    return;
  }
  // KING
  reset();

  for (int i=0; i<Piece::SIZE; i++) {
    const Piece target = new_state.getPieceOf(i);
    addValue(black_king, white_king, target);
  }
}

void osl::eval::endgame::
AttackDefense::updateKingMove(const SimpleState& state, 
			      Position from, Position to)
{
  reset();
  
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
      addValue(king_black, king_white, new_king);
    else
      addValue(king_black, king_white, target);
  }
}

void osl::eval::endgame::
AttackDefense::updateKingMove(const SimpleState& state, 
			      Position from, Position to, Piece captured)
{
  reset();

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
      addValue(king_black, king_white, new_king);
    else if (target == captured)
      addValue(king_black, king_white, captured.captured());
    else 
      addValue(king_black, king_white, target);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
