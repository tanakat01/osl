#ifndef _UTILYTY_LEGAL_MOVES_H
#define _UTILYTY_LEGAL_MOVES_H

#include "osl/numEffectState.h"

namespace osl
{
  class MoveVector;
  namespace utility
  {
    struct LegalMoves
    {
      static void generate(const NumEffectState&, MoveVector&);
    };
  }
}

/* ------------------------------------------------------------------------- */

#endif /* _UTILYTY_LEGAL_MOVES_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
