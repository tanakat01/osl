/* neighboring25.h
 */
#ifndef _NEIGHBORING25_H
#define _NEIGHBORING25_H

#include "osl/simpleState.h"
#include "osl/direction.h"
namespace osl
{
  class Neighboring25
    {
    private:
      static bool hasEffectFromTo(const SimpleState& state,
				  PtypeO ptypeo, Position from, 
				  Position target, Offset offset)
	{
	  target += offset; // 25 近傍全て試すなら手番による符合変換は不要
	  return isOnBoard(target)
	    && state.hasEffectFromTo(ptypeo, from, target);
	}
    public:
      static bool hasEffectToNeighboring25 (const SimpleState& state,
					     PtypeO ptypeo, Position from, 
					     Position target)
	{
	  const Ptype ptype = getPtype(ptypeo);

	  if (! ptypeTable.hasLongMove(ptype))
	    {
	      if (abs(getY(from) - getY(target)) > 4)	// knight だけ4
		return false;
	      if (abs(getX(from) - getX(target)) > 3)
		return false;
	    }
	  else if (ptype == LANCE)
	    {
	      if (abs(getX(from) - getX(target)) > 2)
		return false;
	    }
	  
	  // naive な実装
	  return hasEffectFromTo(state, ptypeo, from, target,newOffset(-2,-2))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset(-1,-2))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset(-0,-2))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset( 1,-2))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset( 2,-2))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset(-2,-1))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset(-1,-1))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset( 0,-1))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset( 1,-1))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset( 2,-1))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset(-2, 0))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset(-1, 0))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset( 0, 0))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset( 1, 0))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset( 2, 0))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset(-2, 1))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset(-1, 1))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset( 0, 1))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset( 1, 1))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset( 2, 1))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset(-2, 2))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset(-1, 2))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset( 0, 2))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset( 1, 2))
	    || hasEffectFromTo(state, ptypeo, from, target,newOffset( 2, 2));
	  
	}
    };
  
} // namespace osl

#endif /* _NEIGHBORING25_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
