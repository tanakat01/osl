/* mate.h
 */
#ifndef _CATEGORY_MATE_H
#define _CATEGORY_MATE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/neighboring8.h"

/**
 * @file
 * 寄せ関係のカテゴリ
 */

namespace osl
{
  namespace category
  {
    class PieceValueTable;
    /**
     * 動いた(drop含む)後の場所から動いた駒が相手玉の8近傍に利く
     * Promote の確率を借りておく
     * (実はCheck の確率の方が成績が良いが，採用しなかった手の確率が高くて困りそうなので)
     */
    struct DirectAttackToKing8 : public StandardProbabilityCategory
    {
      static PieceValueTable probTable;
      static const char *getName() { return "DirectAttackToKing8"; }
    public:
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	const PtypeO ptypeo = getPtypeO(move);
	const Position to = getTo(move);
	const Position opKingPosition =
	  env.state->getKingPosition(alt(env.state->getTurn()));
	return Neighboring8::hasEffectFromNeighboring8
	  (*env.state, ptypeo, to, opKingPosition)
#if 0
	  && (env.state->hasEffectBy(env.state->getTurn(), to)
	      // FIXME: 本来は取り返し値を使うべき
	      || (! env.state->hasEffectBy(alt(env.state->getTurn()), to)))
#endif
	  ;
      }
    };

    /**
     * と金のおそはや など
     */
    struct SlowApproach : public StandardProbabilityCategory
    {
      static PieceValueTable probTable;
      static const char *getName() { return "SlowApproach"; }

      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	if (getCapturePtype(move) != PTYPE_EMPTY)
	  return false;
	if ((getPtype(move) != PPAWN)
	    && (getPtype(move) != PLANCE)
	    && (getPtype(move) != PKNIGHT)
	    && (getPtype(move) != KNIGHT)
	    && (getPtype(move) != GOLD)
	    && (getPtype(move) != SILVER)
	    && (getPtype(move) != PSILVER)
	    && (getPtype(move) != PBISHOP)
	    && (getPtype(move) != PROOK)
	  )
	  return false;
	const Position from = getFrom(move);
	if (from == OFFBOARD)
	  return false;
	const Position to = getTo(move);
	const Position opKingPosition =
	  env.state->getKingPosition(alt(env.state->getTurn()));
	return approaching(from, to, opKingPosition)
	  || (directionTable.nextPosition(getPlayer(move), from, D) == to);
      }
      /** 相手玉に近付いているかどうか */
      static bool approaching(Position from, Position to, Position target)
      {
	// FIXME: sloow
	int fromX = getX(from);
	int fromY = getY(from);
	int toX = getX(to);
	int toY = getY(to);
	int targetX = getX(target);
	int targetY = getY(target);
	return (abs(toY-targetY) < 4)
	  && ((abs(toX-targetX) < abs(fromX-targetX)) // 現実的には敵陣かその直前
	      || (abs(toY-targetY) < abs(fromY-targetY)));
      }
    };
  } // namespace category
} // namespace osl

#endif /* _CATEGORY_MATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
