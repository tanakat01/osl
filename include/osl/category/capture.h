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
    struct ContinueCapture
    {
      static const ProbabilityType probType = STANDARD;
      static const ProbTable& probTable;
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
      struct PositionAction
      {
	const CategoryEnv::effect_state_t *state;
	Position attackFrom;
	Ptype attackerPtype;
	MoveVector *out;
	PositionAction(const CategoryEnv::effect_state_t *s, 
		       Position from, Ptype ptype,
		       MoveVector *o)
	  : state(s), attackFrom(from), attackerPtype(ptype), out(o)
	{
	}
	template<Player P>
	void doAction(Piece, Position pos)
	{
	  const Piece target = state->getPieceAt(pos);
	  if (isPiece(target) && (getOwner(target) == alt(state->getTurn())))
	  {
	    if (isBasic(attackerPtype) && canPromote(attackerPtype)
		&& (canPromotePosition(state->getTurn(), pos)
		    || canPromotePosition(state->getTurn(), attackFrom)))
	    {
	      // promotion move
	      const Move m1 = 
		newMove(attackFrom, pos, promote(attackerPtype),
			getPtype(target), true, state->getTurn());
	      out->push_back(m1);
	    }
	    if ((! isBasic(attackerPtype))
		|| canDropTo(state->getTurn(), attackerPtype, pos))
	    {
	      // no promotion move
	      const Move m2 = 
		newMove(attackFrom, pos, attackerPtype,
			getPtype(target), false, state->getTurn());
	      out->push_back(m2);
	    }
	  }
	}
      };
      static void generate(const CategoryEnv& env, MoveVector& out)
      {
	if (! isEffective(env))
	  return;
	const Move lastLastMove=env.history->lastMove(2);
	const Position attackFrom = getTo(lastLastMove);
	const Piece attacker = env.state->getPieceAt(attackFrom);
	assert(isPiece(attacker));
	if (getOwner(attacker) != env.state->getTurn())
	  return;
	
	PositionAction a(env.state, attackFrom, getPtype(attacker), &out);
	env.state->forEachEffectOfPiece(attacker,a);
      }
    };

  } // namespace category
} // namespace osl

#endif /* _CAPTURE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
