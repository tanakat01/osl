/* evalCompareLarger.h
 */
#ifndef _EVAL_COMPARE_LARGER_H
#define _EVAL_COMPARE_LARGER_H

#include "osl/eval/evalTraits.h"

namespace osl
{
  namespace eval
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
  } // namespace eval
} // namespace osl

#endif /* _EVAL_COMPARE_LARGER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
