#ifndef _GENERATE_SAFE_DROP_MAJOR_PIECE_H
#define _GENERATE_SAFE_DROP_MAJOR_PIECE_H
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/position.h"

namespace osl
{
  namespace move_generator
  {
    template <Player P>
    struct SafeDropMajorPiece
    {
      template <class State, class Action>
      static void generate(const State& state, Action& action)
      {
	bool has_bishop, has_rook;
	int start_y;

	has_bishop = (state.countPiecesOnStand(P, BISHOP) > 0);
	has_rook = (state.countPiecesOnStand(P, ROOK) > 0);

	if (!(has_rook || has_bishop))
	  return;

	if (P == BLACK)
	  start_y = 1;
	else
	  start_y = 7;
	for (int x = 1; x <= 9; x++)
	{
	  for (int y = start_y; y < start_y + 3; y++)
	  {
	    Position position(x, y);
	    if (state.getPieceOnBoard(position).isEmpty()
		&& state.countEffect(alt(P), position) == 0)
	    {
	      if (has_rook)
	      {
		action.dropMove(position, ROOK, P);
	      }
	      if (has_bishop)
	      {
		action.dropMove(position, BISHOP, P);
	      }
	    }
	  }
	}
      }
    };
  }
} // namespace osl

#endif /* _GENERATE_SAFE_DROP_MAJOR_PIECE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
