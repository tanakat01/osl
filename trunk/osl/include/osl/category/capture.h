/* capture.h
 */
#ifndef _CAPTURE_H
#define _CAPTURE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/probTable.h"
#include "osl/moveStack.h"

namespace osl
{
  namespace category
  {
    /**
     * 普通の capture
     */
    struct Capture
    {
      static const ProbabilityType probType = STANDARD;
      static const ProbTable probTable;
      static const char *getName() { return "Capture"; }
      static const int minProb() { return 89; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	return (getCapturePtype(move) != PTYPE_EMPTY);
      }
#if 0
      static void generate(const CategoryEnv& env, MoveVector& out)
      {
	if (state.hasEffectBy(state.getTurn(),to))
	{
	  GenerateCaptureMoves<effect_state_t,StoreMoveAction>::
	    generateMoves(state.getTurn(),state,to,store);
	  otherCaptureProbTable.addProbability(state, rawMoves, limit, moves);
	}
      }
#endif
    };

    /**
     * 直前の直前の自分の指手を続けるもののうち駒をとるもの
     */
    struct ContinueCapture
    {
      static const ProbabilityType probType = FIXED;
      static size_t fixedProb() { return 325; }
      static const char *getName() { return "ContinueCapture"; }
      static bool isEffective(const CategoryEnv& env)
      {
	return env.history->hasLastMove(2);
      }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	const Move lastLastMove=env.history->lastMove(2);
	return (getFrom(move) == getTo(lastLastMove)) 
	  && Capture::isInCategory(env,move);
      }
#if 0
      static void generate(const CategoryEnv& env, MoveVector& out)
      {
	// generate PieceMoves でも使う?
      }
#endif
    };

  } // namespace category
} // namespace osl

#endif /* _CAPTURE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
