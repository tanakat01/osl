/* dualCheckMateSearcher.cc
 */
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/checkmate/dualCheckMateSearcher.tcc"
#include "osl/checkmate/dominanceTable.h"
#include "osl/hashEffectState.h"

namespace osl
{
  namespace checkmate
  {
    // explicit template instantiation
    template class DualCheckMateSearcher<HashEffectState,DominanceTable,LibertyEstimator,PieceCost>;
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
