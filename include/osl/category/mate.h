/* mate.h
 */
#ifndef _CATEGORY_MATE_H
#define _CATEGORY_MATE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
namespace osl
{
  namespace category
  {
    /**
     * 動いた(drop含む)後の場所から動いた駒が相手玉の8近傍に利く
     */
    struct DirectAttackToKing8
    {
      static const ProbabilityType probType = FIXED;
      // DirectAttackToPtypeAroundKing8 が 660-900 だったので適当に
      static size_t fixedProb() { return 800; }
      static const char *getName() { return "DirectAttackToKing8"; }
    private:
      static bool hasEffectFromTo(const CategoryEnv& env,
				  PtypeO ptypeo, Position from, 
				  Position target, Direction d)
      {
	target += directionTable.getOffsetForBlack(DR); // 8 近傍全て試すなら手番による符合変換は不要
	return isOnBoard(target)
	  && env.state->hasEffectFromTo(ptypeo, from, target);
      }
    public:
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	const PtypeO ptypeo = getPtypeO(move);
	const Position to = getTo(move);
	const Position opKingPosition =
	  env.state->getKingPosition(alt(env.state->getTurn()));
	if (hasEffectFromTo(env, ptypeo, to, opKingPosition, UL))
	  return true;
	if (hasEffectFromTo(env, ptypeo, to, opKingPosition, U))
	  return true;
	if (hasEffectFromTo(env, ptypeo, to, opKingPosition, UR))
	  return true;
	if (hasEffectFromTo(env, ptypeo, to, opKingPosition, L))
	  return true;
	if (hasEffectFromTo(env, ptypeo, to, opKingPosition, R))
	  return true;
	if (hasEffectFromTo(env, ptypeo, to, opKingPosition, DL))
	  return true;
	if (hasEffectFromTo(env, ptypeo, to, opKingPosition, D))
	  return true;
	if (hasEffectFromTo(env, ptypeo, to, opKingPosition, DR))
	  return true;
	return false;
      }
    };

  } // namespace category
} // namespace osl

#endif /* _CATEGORY_MATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
