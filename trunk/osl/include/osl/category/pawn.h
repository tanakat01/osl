/* pawn.h
 */
#ifndef _PAWN_H
#define _PAWN_H

#include "osl/category/categoryTraits.h"
#include "osl/category/categoryEnv.h"
#include "osl/moveStack.h"
#include "osl/moveVector.h"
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
      static int fixedProb() { return 263; } //0.161904
      static const char *getName() { return "JoiningPawns"; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	const Move lastMove=env.history->lastMove();
	return (getFrom(move) == OFFBOARD) 
	  && (getPtype(move) == PAWN)
	  && (getCapturePtype(lastMove) == PAWN)
	  && (directionTable.nextPosition(getPlayer(move), getTo(move) ,U)
	      == getTo(lastMove));
      }
      static void generate(const CategoryEnv& env, MoveVector& moves)
      {
	if (! env.history->hasLastMove())
	  return;
	const Move lastMove=env.history->lastMove();
	if (getCapturePtype(lastMove) != PAWN)
	  return;
	const Player P = env.state->getTurn();
	if (! env.state->hasOffBoard(P, PAWN))
	  return;
	const Position to
	  = directionTable.nextPosition(alt(P), getTo(lastMove), U);
	if (env.state->getPieceAt(to) != PIECE_EMPTY)
	  return;
	moves.push_back(newDrop(to, PAWN, P));
      }
    };

    /**
     * 相手の歩を動かした後の歩打
     */
    struct DropAfterOpposingPawn
    {
      static const ProbabilityType probType = FIXED;
      static int fixedProb() { return 385; } // 0.0692099
      static const char *getName() { return "DropAfterOpposingPawn"; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	if (! env.history->hasLastMove()) 
	  return false;
	const Move lastMove=env.history->lastMove();
	const Player P = getPlayer(move);
	return (getFrom(move) == OFFBOARD) 
	  && (getPtype(move) == PAWN)
	  && canPromotePosition(P, directionTable.nextPosition(P,getTo(move),U))
	  && (directionTable.nextPosition(alt(P),getFrom(lastMove),U)
	      == getTo(lastMove))
	  && (getCapturePtype(lastMove) == PAWN)
	  && (getTo(move) == getFrom(lastMove));
      }
      static void generate(const CategoryEnv& env, MoveVector& out)
      {
	if (! env.history->hasLastMove()) 
	  return;
	const Move lastMove=env.history->lastMove();
	const Player P = env.state->getTurn();
	const Position to = getFrom(lastMove);
	if (canPromotePosition(P, directionTable.nextPosition(P, to, U))
	    && (directionTable.nextPosition(alt(P),getFrom(lastMove),U)
		== getTo(lastMove))
	    && (getCapturePtype(lastMove) == PAWN)
	    && env.state->hasOffBoard(P, PAWN)
	    && (env.state->getPieceAt(to) == PIECE_EMPTY)
	    && (canDropTo(P, PAWN, to)))
	{
	  out.push_back(newDrop(to, PAWN, P));
	}
      }
    };
  } // namespace category
} // namespace osl

#endif /* _PAWN_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
