/* promote.h
 */
#ifndef _CATEGORY_PROMOTE_H
#define _CATEGORY_PROMOTE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/probTable.h"

namespace osl
{
  namespace category
  {
    /**
     * 普通の promote
     * capture の後で確率をはかっているので，移動先は空白が前提
     */
    struct Promote
    {
      static const ProbabilityType probType = STANDARD;
      static const ProbTable probTable;
      static const char *getName() { return "Promote"; }
      static const int minProb() { return 296; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	return getPromoteMask(move) 
	  && (env.state->getPieceAt(getTo(move)) == PIECE_EMPTY);
      }
#if 0
      static void generate(const CategoryEnv& env, MoveVector& out)
      {
	if ((p==PIECE_EMPTY)
	    && (canPromotePosition(state.getTurn(),to)))
	  GeneratePromoteMoves<effect_state_t,StoreMoveAction>::
	    generateMoves(state.getTurn(),state,to,store);
      }
#endif
    };
#if 0
  template <class State, class Action>
  struct GeneratePromoteMoves
  {
    template <Player P>
    static void generateMoves(const State& state, Position to, Action& action)
    {
      SimplePromoteMoveAction<Action> ac(action);
      state.template forEachEffect<P, SimplePromoteMoveAction<Action> >
	(to,ac);
    }
    static void generateMoves(Player P, const State& state, Position to,
		       Action& store)
    {
      if (P == BLACK)
	GeneratePromoteMoves::template generateMoves<BLACK>(state, to, store);
      else
	GeneratePromoteMoves::template generateMoves<WHITE>(state, to, store);
    }
  };

#endif

  } // namespace category
} // namespace osl

#endif /* _CATEGORY_PROMOTE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
