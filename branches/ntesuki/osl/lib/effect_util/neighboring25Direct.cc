/* neighboring25Direct.cc
 */
#include "osl/effect_util/neighboring25Direct.h"
#include "osl/effect_util/neighboring8Direct.h"

bool osl::effect_util::
Neighboring25Direct::hasEffectFromTo(const NumEffectState& state,
				     PtypeO ptypeo, Position from, 
				     Position target, Offset offset)
{
  target += offset; // 25 近傍全て試すなら手番による符合変換は不要
  return target.isOnBoard()
    &&  Neighboring8Direct::hasEffect(state, ptypeo,
				      from, target);
}

bool osl::effect_util::
Neighboring25Direct::hasEffectNaive(const NumEffectState& state,
				    PtypeO ptypeo, Position from, 
				    Position target)
{
  return 
    hasEffectFromTo(state, ptypeo, from, target, newOffset(-1,-1))
    ||
    hasEffectFromTo(state, ptypeo, from, target, newOffset(-1, 1))
    ||
    hasEffectFromTo(state, ptypeo, from, target, newOffset( 1,-1))
    ||
    hasEffectFromTo(state, ptypeo, from, target, newOffset( 1, 1))
    ;
	
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
