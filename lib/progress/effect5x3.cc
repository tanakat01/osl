/* effect5x3.cc
 */
#include "osl/progress/effect5x3.h"
#include "osl/progress/effect5x3Table.h"
#include "osl/pieceStand.h"

int osl::progress::
Effect5x3::makeProgressAll(Player defense, const NumEffectState& state,
			   Position king)
{  
  return makeProgressArea(alt(defense), state, king) 
    + makeProgressStand(alt(defense), state);
}

int osl::progress::
Effect5x3::makeProgressArea(Player attack, const NumEffectState& state,
			   Position king)
{  
  const Position center = Centering5x3::adjustCenter(king);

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
	  sum_effect += state.countEffect(attack, target) * 16;
	  sum_effect -= (state.countEffect(attack, target) *
			 std::abs(king.x() - x));
	}
    }
  return sum_effect / 2;
}

int osl::progress::
Effect5x3::makeProgressStand(Player attack, const NumEffectState& state)
{  
  // »ý¶ð
  int sum_pieces = 0;
  sum_pieces += state.countPiecesOnStand<PAWN>(attack)*Effect5x3Table::StandPAWN;
  sum_pieces += state.countPiecesOnStand<LANCE>(attack)*Effect5x3Table::StandLANCE;
  sum_pieces += state.countPiecesOnStand<KNIGHT>(attack)*Effect5x3Table::StandKNIGHT;
  sum_pieces += state.countPiecesOnStand<SILVER>(attack)*Effect5x3Table::StandSILVER;
  sum_pieces += state.countPiecesOnStand<GOLD>(attack)*Effect5x3Table::StandGOLD;
  sum_pieces += state.countPiecesOnStand<BISHOP>(attack)*Effect5x3Table::StandBISHOP;
  sum_pieces += state.countPiecesOnStand<ROOK>(attack)*Effect5x3Table::StandROOK;
  return sum_pieces;
}

void osl::progress::
Effect5x3::updateStand(int& old_stand, Move last_move)
{
  if (last_move.isDrop()) {
    const Ptype ptype = last_move.ptype();
    old_stand -= Effect5x3_Table.piecesOnStand(ptype);
    return;
  }
  const Ptype ptype = last_move.capturePtype();
  if (ptype == PTYPE_EMPTY) {
    return;
  }
  old_stand += Effect5x3_Table.piecesOnStand(unpromote(ptype));
}

void osl::progress::
Effect5x3::update(const NumEffectState& new_state, Move last_move)
{
  const Player pl = last_move.player();
  updateStand(stand_progresses[playerToIndex(alt(pl))], last_move);
  progresses[playerToIndex(WHITE)]=makeProgressArea(BLACK,new_state,new_state.getKingPosition<WHITE>());
  progresses[playerToIndex(BLACK)]=makeProgressArea(WHITE,new_state,new_state.getKingPosition<BLACK>());
  progresses[playerToIndex(BLACK)]+=stand_progresses[playerToIndex(BLACK)];
  progresses[playerToIndex(WHITE)]+=stand_progresses[playerToIndex(WHITE)];
}

osl::progress::Effect5x3 osl::progress::
Effect5x3::expect(const NumEffectState& state, Move move) const
{
  Effect5x3 new_progress = *this;
  if (move.capturePtype() != PTYPE_EMPTY) {
    const Player alt_pl = alt(move.player());
    int old = stand_progresses[playerToIndex(alt_pl)];
    updateStand(new_progress.stand_progresses[playerToIndex(alt_pl)], move);
    new_progress.progresses[playerToIndex(alt_pl)] += new_progress.stand_progresses[playerToIndex(alt_pl)] - old;
  }
  return new_progress;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
