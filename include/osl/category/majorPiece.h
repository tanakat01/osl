#ifndef OSL_CATEGORY_MAJOR_PIECE_H
#define OSL_CATEGORY_MAJOR_PIECE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/probTable.h"
#include "osl/container/moveStack.h"
#include "osl/move_action/store.h"
#include "osl/move_generator/safeDropMajorPiece.h"

namespace osl
{
  namespace category
  {
    struct SafeDropMajorPiece : public FixedProbabilityCategory
    {
      static FixedValueTable probTable; // 321
      static const char *getName() { return "SafeDropMajorPiece"; }
      static void generate(const CategoryEnv& env, MoveVector& out) {
	move_action::Store store(out);
	if (env.state->getTurn() == BLACK)
	  move_generator::SafeDropMajorPiece<BLACK>::generate(*env.state, store);
	else
	  move_generator::SafeDropMajorPiece<WHITE>::generate(*env.state, store);
      }
    };

    struct PrepareRookPromotion : public FixedProbabilityCategory
    {
      static FixedValueTable probTable; // 300
      static const char *getName() { return "PrepareRookPromotion"; }
      static size_t getIndex(const CategoryEnv&, Move)
      {
	return 0;
      }
      static std::pair<bool,size_t>
      getIndexIf(const CategoryEnv& e, Move m, int /*piece_value*/)
      {
	if (!isInCategory(e, m))
	  return std::make_pair(false, 0u);
	return std::make_pair(true, getIndex(e,m));
      }

      static bool isInCategory(const CategoryEnv& e, Move m)
      {
	Player p = e.state->getTurn();
	if (m.ptype() == ROOK && !m.to().canPromote(p)
	    && (m.from().y() == m.to().y() ||
		isPiece(m.capturePtype()))
	    && !e.state->hasEffectBy(alt(p), m.to()))
	{
	  for (Position pos = Board_Table.nextPosition(p, m.to(), U);
	       pos.isOnBoard();
	       pos = Board_Table.nextPosition(p, pos, U))
	  {
	    Piece piece = e.state->getPieceOnBoard(pos);
	    if (!piece.isEmpty() && piece.owner() == p)
	      return false;

	    if (pos.canPromote(p) &&
		! e.state->hasEffectBy(alt(p), pos))
	      return true;

	    if (!piece.isEmpty())
	      return false;
	  }
	}
	return false;
      }
    };

    // 歩だけじゃなくても良いかも
    struct RookAddPawnSupport : public FixedProbabilityCategory
    {
      static FixedValueTable probTable; // 400
      static const char *getName() { return "RookAddPawnSupport"; }
      static size_t getIndex(const CategoryEnv&, Move)
      {
	return 0;
      }
      static std::pair<bool,size_t>
      getIndexIf(const CategoryEnv& e, Move m, int /*piece_value*/)
      {
	if (!isInCategory(e, m))
	  return std::make_pair(false, 0u);
	return std::make_pair(true, getIndex(e,m));
      }

      static bool isInCategory(const CategoryEnv& e, Move m)
      {
	Player p = e.state->getTurn();
	if (m.ptype() == ROOK
	    && (m.from().y() == m.to().y() ||
		isPiece(m.capturePtype()))
	    && !e.state->hasEffectBy(alt(p), m.to())
	    && e.state->isPawnMaskSet(p, m.to().x()))
	{
	  for (Position pos = Board_Table.nextPosition(p, m.to(), U);
	       pos.isOnBoard();
	       pos = Board_Table.nextPosition(p, pos, U))
	  {
	    Piece piece = e.state->getPieceOnBoard(pos);
	    if (!piece.isEmpty())
	    {
	      if (piece.ptype() == PAWN && piece.owner() == p)
	      {
		const Position target = Board_Table.nextPosition(p, pos, U);
		if (target.isOnBoard() && target.canPromote(p) &&
		    e.state->countEffect(BLACK, target) ==
		    e.state->countEffect(WHITE, target))
		{
		  return true;
		}
	      }
	      return false;
	    } 
	  }
	}
	return false;
      }
    };
  }
}

#endif // OSL_CATEGORY_MAJOR_PIECE_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
