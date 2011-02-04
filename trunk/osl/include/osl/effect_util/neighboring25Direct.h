/* neighboring25Direct.h
 */
#ifndef EFFECT_UTIL_NEIGHBORING25DIRECT_H
#define EFFECT_UTIL_NEIGHBORING25DIRECT_H

#include "osl/state/simpleState.h"
#include "osl/state/numEffectState.h"

namespace osl
{
  namespace effect_util
  {
    class Neighboring25Direct
    {
    private:
      static bool hasEffectFromTo(const NumEffectState& state,
				  PtypeO ptypeo, Square from, 
				  Square target, Offset offset);
    public:
      static bool hasEffectNaive (const NumEffectState& state,
				  PtypeO ptypeo, Square from, 
				  Square target);
      static bool hasEffect(const NumEffectState& state,
			    PtypeO ptypeo, Square from, 
			    Square target)
      {
	return hasEffectNaive(state, ptypeo, from, target);
      }
      
    };
  } // namespace effect_util
  using effect_util::Neighboring25Direct;
} // namespace osl

#endif /* _NEIGHBORING25_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
