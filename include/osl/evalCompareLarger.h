/* evalCompareLarger.h
 */
#ifndef _EVAL_COMPARE_LARGER_H
#define _EVAL_COMPARE_LARGER_H

#include "osl/evalTraits.h"

namespace osl
{
  /**
   * Âç¤­¤¤½ç¤ËÊÂ¤Ù¤ëÈæ³Ó
   */
  template <Player P> struct EvalCompareLarger
  {
    bool operator()(int l, int r) const
    {
      return EvalTraits<P>::betterThan(l, r);
    }
  };
} // namespace osl

#endif /* _EVAL_COMPARE_LARGER_H */
