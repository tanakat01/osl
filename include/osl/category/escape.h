/* escape.h
 */
#ifndef _ESCAPE_H
#define _ESCAPE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/probTable.h"

namespace osl
{
  namespace category
  {
    /**
     * ÉáÄÌ¤Î escape
     */
    struct Escape
    {
      static const ProbabilityType probType = STANDARD;
      static const ProbTable probTable;
      static const char *getName() { return "Escape"; }
      static const int minProb() { return 292; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	const Position from = getFrom(move);
	return env.state->hasEffectBy(alt(getPlayer(move)),from);
      }
#if 0
      static void generate(const CategoryEnv& env, MoveVector& out)
      {
	if ((getOwner(p)==state.getTurn())
	    && (state.hasEffectBy(alt(state.getTurn()),to)))
	{
	  const Piece attackPiece=state.
	    hasEffectPiece(alt(state.getTurn()),to);
	  GenerateEscapeMoves<effect_state_t,StoreMoveAction>::
	    generateMoves(state,state.getTurn(),p,
			  getPosition(attackPiece),store);

	}
      }
#endif
    };

  } // namespace category
} // namespace osl

#endif /* _ESCAPE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
