/* neighboring8.h
 */
#ifndef _NEIGHBORING8_H
#define _NEIGHBORING8_H

#include "osl/simpleState.h"
#include "osl/direction.h"

namespace osl
{
  struct Neighboring8
  {
    class Table
    {
      struct Entry
      {
	bool has_unblockable_effect;
	Offset nearest;
	Entry() : has_unblockable_effect(false), nearest(OFFSET_ZERO)
	{
	}
      };
      CArray2d<Entry,PTYPEO_SIZE,OFFSET32_SIZE> table;
    private:
      void init(Player);
    public:
      Table();
      bool hasEffectFromNeighboring8(const SimpleState& state,
				     PtypeO ptypeo, Position from, 
				     Position target) const
      {
	const Offset32 offset32 = positionDiff(target, from);
	const Entry& e = table[ptypeOIndex(ptypeo)][offset32Index(offset32)];
	if (e.has_unblockable_effect)
	  return true;
	if (! e.nearest)
	  return false;
	assert(ptypeTable.hasLongMove(getPtype(ptypeo)));
	const Position nearest = from+e.nearest;
	if (! isOnBoard(nearest)) // getPieceAt == PTYPE_EDGE の方が速い?
	{
	  return false;
	}
	return state.isEmptyBetween(from, nearest, false);
      }
    };
    static const Table table;
    static bool hasEffectFromNeighboring8(const SimpleState& state,
					  PtypeO ptypeo, Position from, 
					  Position target)
    {
      return table.hasEffectFromNeighboring8(state, ptypeo, from, target);
    }
  private:
    static bool hasEffectFromTo(const SimpleState& state,
				PtypeO ptypeo, Position from, 
				Position target, Direction d)
    {
      target += directionTable.getOffsetForBlack(d); // 8 近傍全て試すなら手番による符合変換は不要
      return isOnBoard(target)
	&& state.hasEffectFromTo(ptypeo, from, target);
    }
  public:
    static bool hasEffectFromNeighboring8Naive(const SimpleState& state,
					       PtypeO ptypeo, Position from, 
					       Position target)
    {
      const Ptype ptype = getPtype(ptypeo);
      if (! ptypeTable.hasLongMove(ptype))
      {
	if (abs(getY(from) - getY(target)) > 3)	// knight だけ3
	  return false;
	if (abs(getX(from) - getX(target)) > 2)
	  return false;
      }
      else if (ptype == LANCE)
      {
	if (abs(getX(from) - getX(target)) > 1)
	  return false;
      }

      // naive な実装
      return hasEffectFromTo(state, ptypeo, from, target, UL)
	|| hasEffectFromTo(state, ptypeo, from, target, U)
	|| hasEffectFromTo(state, ptypeo, from, target, UR)
	|| hasEffectFromTo(state, ptypeo, from, target, L)
	|| hasEffectFromTo(state, ptypeo, from, target, R)
	|| hasEffectFromTo(state, ptypeo, from, target, DL)
	|| hasEffectFromTo(state, ptypeo, from, target, D)
	|| hasEffectFromTo(state, ptypeo, from, target, DR);
    }
    static bool isNeighboring8(Position from,Position to)
    {
      return (from != to)
	&& (to == from+directionTable.getShortOffsetNotKnight(positionDiff(to,from)));
    }
  };

} // namespace osl

#endif /* _NEIGHBORING8_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
