/* escape.h
 */
#ifndef _ESCAPE_H
#define _ESCAPE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/probTable.h"
#include "osl/moveStack.h"

namespace osl
{
  namespace category
  {
    /**
     * 直前の駒による(openでない)attackをかけられた駒が動く
     * 逃げているかどうかはチェックしていない
     * FIXME: 本当は直前の攻撃が深刻かどうかを取り返し値を見て評価すべき
     */
    struct ImmediateEscape
    {
      static const ProbabilityType probType = FIXED;
      static int fixedProb() { return 437; }
      static const char *getName() { return "ImmediateEscape"; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	if (!env.history->hasLastMove()) 
	  return false;
	if (getFrom(move)==OFFBOARD) 
	  return false;
	const Move lastMove=env.history->lastMove();
	return env.state->hasEffectFromTo
	  (getPtypeO(lastMove),getTo(lastMove),getFrom(move));
      }
    };
    /**
     * 普通の escape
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
