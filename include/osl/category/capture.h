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
    struct Capture : public StandardProbabilityCategory
    {
      static const PieceValueTable probTable;
      static const int minProb() { return 89; }
      static const char *getName() { return "Capture"; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	return (getCapturePtype(move) != PTYPE_EMPTY);
      }
#if 0
      static void generate(const CategoryEnv& env, MoveVector& out)
      {
	// 相手の駒に対してループを回す
	if (state.hasEffectBy(state.getTurn(),to))
	{
	  GenerateCaptureMoves<effect_state_t,StoreMoveAction>::
	    generateMoves(state.getTurn(),state,to,store);
	}
      }
#endif
    };

    /**
     * 直前の直前の自分の指手を続けるもののうち駒をとるもの
     * とりあえず Capture の表を借りる
     */
    struct ContinueCapture : public StandardProbabilityCategory
    {
      static const PieceValueTable& probTable;
      // static int fixedProb() { return 325; }
      static const int minProb() { return Capture::minProb(); }
      static const char *getName() { return "ContinueCapture"; }
      static bool isEffective(const CategoryEnv& env)
      {
	return env.history->hasLastMove(2);
      }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	if (! isEffective(env))
	  return false;
	const Move lastLastMove=env.history->lastMove(2);
	return (getFrom(move) == getTo(lastLastMove)) 
	  && Capture::isInCategory(env,move);
      }
      struct PositionAction;
      static void generate(const CategoryEnv& env, MoveVector& out);
    };

  } // namespace category
} // namespace osl

#endif /* _CAPTURE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
