/* checkmateSearcher.cc
 */

// #define CHECKMATE_DEBUG

#include "osl/checkmate/checkmateSearcher.h"
#include "osl/checkmate/checkmateSearcher.tcc"
#include "osl/hashEffectState.h"

namespace osl
{
  template CheckmateSearcher<BLACK,HashEffectState>;
  template CheckmateSearcher<WHITE,HashEffectState>;
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
