/* checkmateSearcher.cc
 */

#include "osl/checkmate/checkmateSearcher.h"
#include "osl/checkmate/checkmateSearcher.tcc"
#include "osl/checkmate/simpleCheckHashTable.h"
#include "osl/checkmate/dominanceTable.h"
#include "osl/hashEffectState.h"

namespace osl
{
  namespace checkmate
  {
    template class CheckmateSearcher<HashEffectState,SimpleCheckHashTable>;
    template class CheckmateSearcher<HashEffectState,DominanceTable>;
  }
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
