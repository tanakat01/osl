/* neighboring8.h
 */
#ifndef _NEIGHBORING8_H
#define _NEIGHBORING8_H

#include "osl/state/simpleState.h"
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
	Entry() : has_unblockable_effect(false), nearest(Offset::ZERO())
	{
	}
      };
      CArray2d<Entry,PTYPEO_SIZE,Offset32::SIZE> table;
    private:
      void init(Player);
    public:
      Table();
      bool hasEffectFromNeighboring8(const SimpleState& state,
				     PtypeO ptypeo, Position from, 
				     Position target) const
      {
	const Offset32 offset32 = Offset32(target, from);
	const Entry& e = table[ptypeOIndex(ptypeo)][offset32.index()];
	if (e.has_unblockable_effect)
	  return true;
	if (e.nearest.zero())
	  return false;
	assert(Ptype_Table.hasLongMove(getPtype(ptypeo)));
	const Position nearest = from+e.nearest;
	if (! nearest.isOnBoard())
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
      target += Board_Table.getOffsetForBlack(d); // 8 近傍全て試すなら手番による符合変換は不要
      return target.isOnBoard()
	&& state.hasEffectFromTo(ptypeo, from, target);
    }
  public:
    static bool hasEffectFromNeighboring8Naive(const SimpleState& state,
					       PtypeO ptypeo, Position from, 
					       Position target);
    static bool isNeighboring8(Position from,Position to)
    {
      return (from != to)
	&& (to == from+Board_Table.getShortOffsetNotKnight(Offset32(to,from)));
    }
  };

} // namespace osl

#endif /* _NEIGHBORING8_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
