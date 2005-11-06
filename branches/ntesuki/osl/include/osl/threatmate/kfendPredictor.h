/* kfendPredictor.h
 */
#ifndef _KFENDPREDICTOR_H
#define _KFENDPREDICTOR_H

#include "osl/state/numEffectState.h"
#include "osl/effect_util/neighboring8Direct.h"

namespace osl
{
  namespace threatmate
  {
    class KfendPredictor
    {
    public:
      bool predict(const NumEffectState& state, const Move move);
    };

  } // namespace threatmate
} // namespace osl

#endif /* _KFENDPREDICTOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
