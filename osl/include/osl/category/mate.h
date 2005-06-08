/* mate.h
 */
#ifndef _CATEGORY_MATE_H
#define _CATEGORY_MATE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/ptypePtypeProbTable.h"
#include "osl/container/moveStack.h"
#include "osl/effect_util/neighboring8Direct.h"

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
     */
    struct DirectAttackToKing8 : public TableProbabilityCategory
    {
      static Interpolator<PtypePtypeProbTable> probTable;
      static const char *getName() { return "DirectAttackToKing8"; }
    public:
      static std::pair<bool,size_t> 
      getIndexIf(const CategoryEnv& env, Move move, int piece_value)
      {
	const PtypeO ptypeo = move.ptypeO();
	const Position to = move.to();
	const Position op_king =
	  env.state->getKingPosition(alt(env.state->getTurn()));
	if (! Neighboring8Direct::hasEffect(*env.state, ptypeo, to, 
					    op_king))
	  return std::make_pair(false,0u);
	// 連続攻撃
	const Move last_attack = env.history->lastMove(2);
	Ptype attack_ptype = PTYPE_EMPTY;
	if (last_attack.isNormal() 
	    && Neighboring8Direct::hasEffect(*env.state, last_attack.ptypeO(), 
					     last_attack.to(), op_king))
	  attack_ptype = last_attack.ptype();
	const bool has_support 
	  = ((env.state->countEffect(move.player(), to) + (move.isDrop() ? 1 : 0))
	     >= 2);
	const size_t index = 
	  probTable.getIndex(move.ptype(), has_support, 
			     attack_ptype, piece_value);
	return std::make_pair(true, index);
      }
    };

    /**
     * と金のおそはや など
     */
    struct SlowApproach : public StandardProbabilityCategory
    {
      static Interpolator<PieceValueTable> probTable;
      static const char *getName() { return "SlowApproach"; }

      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	if (move.capturePtype() != PTYPE_EMPTY)
	  return false;
	if ((move.ptype() != PPAWN)
	    && (move.ptype() != PLANCE)
	    && (move.ptype() != PKNIGHT)
	    && (move.ptype() != KNIGHT)
	    && (move.ptype() != GOLD)
	    && (move.ptype() != SILVER)
	    && (move.ptype() != PSILVER)
	    && (move.ptype() != PBISHOP)
	    && (move.ptype() != PROOK)
	  )
	  return false;
	const Position from = move.from();
	if (from == Position::STAND())
	  return false;
	const Position to = move.to();
	const Position op_king =
	  env.state->getKingPosition(alt(env.state->getTurn()));
	return approaching(from, to, op_king)
	  || (Board_Table.nextPosition(move.player(), from, D) == to);
      }
      /** 相手玉に近付いているかどうか */
      static bool approaching(Position from, Position to, Position target)
      {
	// FIXME: sloow
	int fromX = from.x();
	int fromY = from.y();
	int toX = to.x();
	int toY = to.y();
	int targetX = target.x();
	int targetY = target.y();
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
