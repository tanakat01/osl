/* effect5x3.cc
 */
#include "osl/progress/effect5x3.h"
#include "osl/apply_move/applyMove.h"

int osl::progress::
Effect5x3::makeProgress(Player defense, const NumEffectState& state)
{
  const Position king = state.getKingPosition(defense);
  const Position center = Centering5x3::adjustCenter(king);

  const Player attack = alt(defense);

  const int min_x = center.x() - 2;
  const int max_x = center.x() + 2;
  const int min_y = center.y() - 1;
  const int max_y = center.y() + 1;

  // Íø¤­
  int sum_effect = 0;

  for (int x=min_x; x<=max_x; ++x)
  {
    for (int y=min_y; y<=max_y; ++y)
    {
      const Position target(x,y);
      sum_effect += state.countEffect(attack, target);
    }
  }

  // »ý¶ð
  int sum_pieces = 0;
  sum_pieces += state.countPiecesOnStand(attack, PAWN  );
  sum_pieces += state.countPiecesOnStand(attack, LANCE ) * 4;
  sum_pieces += state.countPiecesOnStand(attack, KNIGHT) * 8;
  sum_pieces += state.countPiecesOnStand(attack, SILVER) * 8;
  sum_pieces += state.countPiecesOnStand(attack, GOLD  ) * 8;
  sum_pieces += state.countPiecesOnStand(attack, BISHOP) * 12;
  sum_pieces += state.countPiecesOnStand(attack, ROOK  ) * 12;

  return sum_effect * 8 + sum_pieces;
}

int osl::progress::
Effect5x3::progress16AfterMove(const NumEffectState& state, Move move) const
{
  // dummy implementation for prototyping
  NumEffectState state_copy(state);
  ApplyMoveOfTurn::doMove(state_copy, move);
  Effect5x3 new_progress(state_copy);
  return new_progress.progress16();
}

void osl::progress::
Effect5x3::doSimpleMove(const NumEffectState& state,
			Position from, Position to,  int promote_mask)
{
  // dummy implementation for prototyping
  const Ptype old_ptype = state.getPieceOnBoard(from).ptype();
  const Ptype new_ptype = (promote_mask ? promote(old_ptype) : old_ptype);
  const Move move(from, to, new_ptype, PTYPE_EMPTY, 
		  promote_mask, state.getTurn());

  NumEffectState state_copy(state);
  ApplyMoveOfTurn::doMove(state_copy, move);
  Effect5x3 new_progress(state_copy);
  *this = new_progress;
}

void osl::progress::
Effect5x3::doDropMove(const NumEffectState& state,Position to,Ptype ptype)
{
  // dummy implementation for prototyping
  const Move move(to, ptype, state.getTurn());

  NumEffectState state_copy(state);
  ApplyMoveOfTurn::doMove(state_copy, move);
  Effect5x3 new_progress(state_copy);
  *this = new_progress;
}

void osl::progress::
Effect5x3::doCaptureMove(const NumEffectState& state,
			 Position from, Position to, 
			 Piece victim,int promote_mask)
{
  // dummy implementation for prototyping
  const Ptype old_ptype = state.getPieceOnBoard(from).ptype();
  const Ptype new_ptype = (promote_mask ? promote(old_ptype) : old_ptype);
  const Move move(from, to, new_ptype, victim.ptype(), 
		  promote_mask, state.getTurn());

  NumEffectState state_copy(state);
  ApplyMoveOfTurn::doMove(state_copy, move);
  Effect5x3 new_progress(state_copy);
  *this = new_progress;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
