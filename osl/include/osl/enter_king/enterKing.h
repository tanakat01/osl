/* enterKing.h
 */
#ifndef OSl_ENTERKING_H
#define OSl_ENTERKING_H

#include "osl/effect_util/effectUtil.h"
#include "osl/state/numEffectState.h"
#include "osl/move.h"
#include "osl/pieceStand.h"

namespace osl
{
  namespace enter_king
  {
    struct EnterKing
    {
      static bool canDeclareWin(const NumEffectState& state);
    };

  } // namespace enter_king
  using enter_king::EnterKing;
} // namespace osl

#endif /* OSl_ENTERKING_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
