/* pawn.h
 */
#ifndef OSL_CATEGARY_GOLD_H
#define OSL_CATEGARY_GOLD_H

#include "osl/category/categoryTraits.h"
#include "osl/category/categoryEnv.h"
#include "osl/container/moveStack.h"
#include "osl/container/moveVector.h"
namespace osl
{
  namespace category
  {
    struct LureGoldDiagonally : public FixedProbabilityCategory
    {
      static FixedValueTable probTable; // 400
      static const char *getName() { return "LureGoldDiagonally"; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	if (env.limit < 400)
	  return false;
	if (! move.isDrop())
	  return false;
	if (! (move.ptype() == SILVER || move.ptype() == GOLD ||
	       move.ptype() == BISHOP))
	  return false;
	const Position kingPosition = env.state->getKingPosition(alt(env.state->getTurn()));
	const int x_diff = kingPosition.x() - move.to().x();
	if (x_diff < -2 || x_diff > 2 || x_diff == 0)
	  return false;

	const Player player = env.state->getTurn();
	if (!(env.state->hasPieceOnStand(player, GOLD) ||
	      env.state->hasPieceOnStand(player, ROOK)))
	  return false;

	if ((move.ptype() == GOLD &&
	     env.state->countPiecesOnStand(player, GOLD) < 2)
	    || (move.ptype() == ROOK &&
		env.state->countPiecesOnStand(player, ROOK) < 2))
	  return false;

	const Position r = Board_Table.nextPosition(player, move.to(), R);
	if (!r.isOnBoard())
	  return false;
	const Position ru = Board_Table.nextPosition(player,
						     r, U);
	if (!ru.isOnBoard())
	  return false;
	const Piece ru_piece = env.state->getPieceAt(ru);
	if ((Board_Table.nextPosition(player, ru, U) == kingPosition
	     || Board_Table.nextPosition(player, ru, R) == kingPosition)
	    && !ru_piece.isEmpty() && ru_piece.ptype() == GOLD
	    && env.state->hasEffectBy(player, ru))
	  return true;

	const Position l = Board_Table.nextPosition(player, move.to(), L);
	if (!l.isOnBoard())
	  return false;
	const Position lu = Board_Table.nextPosition(player,
						     l, U);
	if (!lu.isOnBoard())
	  return false;
	const Piece lu_piece = env.state->getPieceAt(lu);
	if ((Board_Table.nextPosition(player, lu, U) == kingPosition
	     || Board_Table.nextPosition(player, lu, L) == kingPosition)
	    && !lu_piece.isEmpty() && lu_piece.ptype() == GOLD
	    && env.state->hasEffectBy(player, lu))
	  return true;
	return false;
      }
    };
  } // namespace category
} // namespace osl

#endif /* OSL_CATEGARY_GOLD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
