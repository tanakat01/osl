/* effect5x3.cc
 */
#include "osl/progress/effect5x3.h"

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


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
