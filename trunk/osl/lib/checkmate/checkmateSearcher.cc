/* checkmateSearcher.cc
 */

// #define CHECKMATE_DEBUG

#include "osl/checkmate/checkmateSearcher.h"
#include "osl/checkmate/checkmateSearcher.tcc"
#include "osl/hashEffectState.h"

namespace osl
{
  template checkmate::CheckmateSearcher<BLACK,HashEffectState>;
  template checkmate::CheckmateSearcher<WHITE,HashEffectState>;
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
