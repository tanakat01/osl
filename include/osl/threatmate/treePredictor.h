/* treePredictor.h
 */
#ifndef _TREEPREDICTOR_H
#define _TREEPREDICTOR_H

#include "osl/state/numEffectState.h"
#include "osl/effect_util/neighboring8Direct.h"
#include "osl/checkmate/king8Info.h"
#include "osl/misc/bitOp.h"
#include "osl/progress/ml/newProgress.h"

namespace osl
{
  namespace threatmate
  {
    class TreePredictor
    {
    public:
      bool predict(const NumEffectState& state, const Move move);
      double probability(const NumEffectState& state, const Move move);
    };
  } // namespace threatmate
} // namespace osl

#endif /* _TREEPREDICTOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
