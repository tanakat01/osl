/* validMove.h
 */
#ifndef _SEARCH_VALIDMOVE_H
#define _SEARCH_VALIDMOVE_H

#include "osl/state/numEffectState.h"

namespace osl
{
  namespace search
  {
    struct ValidMove
    {
      /**
       * KillerMoveTable などに登録された指手の正しさ
       * を調べる．
       */
      static bool isValid(const NumEffectState& state, Move m);
    };
  } // namespace search
} // namespace osl

#endif /* _SEARCH_VALIDMOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
