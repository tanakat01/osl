/* pawn.h
 */
#ifndef _PAWN_H
#define _PAWN_H

#include "osl/category/categoryTraits.h"
#include "osl/category/categoryEnv.h"
#include "osl/moveStack.h"
namespace osl
{
  namespace category
  {
    /**
     * 継ぎ歩 
     * 継ぎ歩は相手が歩だけの様な気もするが連続する叩きもかねて
     */
    struct JoiningPawns
    {
      static const ProbabilityType probType = FIXED;
      static size_t fixedProb() { return 263; } //0.161904
      static const char *getName() { return "JoiningPawns"; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	if (! env.history->hasLastMove())
	  return false;
	const Move lastMove=env.history->lastMove();
	return (getFrom(move) == OFFBOARD) 
	  && (getPtype(move) == PAWN)
	  && (getCapturePtype(lastMove) == PAWN)
	  && (directionTable.nextPosition(getPlayer(move), getTo(move) ,U)
	      == getTo(lastMove));
      }
    };

  } // namespace category
} // namespace osl

#endif /* _PAWN_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
