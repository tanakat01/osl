/* dualCheckMateSearcher.cc
 */
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/checkmate/dualCheckMateSearcher.tcc"
#include "osl/checkmate/checkmateSearcher.tcc"
#include "osl/checkmate/simpleCheckHashTable.h"
#include "osl/checkmate/dominanceTable.h"
#include "osl/checkmate/nullCost.h"
#include "osl/hashEffectState.h"

namespace osl
{
  namespace checkmate
  {
    // explicit template instantiation
    template class DualCheckMateSearcher<HashEffectState,DominanceTable,LibertyEstimator,PieceCost>;
    template class DualCheckMateSearcher<HashEffectState,DominanceTable,PureLibertyEstimator,NullCost>;

    // TODO: SimpleCheckHashTable は test と checkstat しか使ってないはずなので，
    // コンパイル時間節約のために移動して良い
    template class DualCheckMateSearcher<HashEffectState,SimpleCheckHashTable,LibertyEstimator,PieceCost>;
    template class DualCheckMateSearcher<HashEffectState,SimpleCheckHashTable,PureLibertyEstimator,NullCost>;
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
