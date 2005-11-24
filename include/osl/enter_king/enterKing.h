/* enterKing.h
 */
#ifndef _ENTERKING_H
#define _ENTERKING_H

#include "osl/effect_util/effectUtil.h"
#include "osl/state/hashEffectState.h"
#include "osl/move.h"
#include "osl/pieceStand.h"

namespace osl
{
  namespace enter_king
  {
    class EnterKing
    {
    public:
      bool canDeclareWin(const HashEffectState& state);
    };

  } // namespace enter_king
} // namespace osl

#endif /* _ENTERKING_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
