/* dualCheckMateSearcher.cc
 */
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/checkmate/dualCheckMateSearcher.tcc"
#include "osl/checkmate/checkmateSearcher.tcc"
#include "osl/checkmate/oracleProver.tcc"
#include "osl/checkmate/simpleCheckHashTable.h"
#include "osl/checkmate/dominanceTable.h"
#include "osl/checkmate/nullEstimator.h"
#include "osl/checkmate/nullCost.h"
#include "osl/hashEffectState.h"

namespace osl
{
  namespace checkmate
  {
    // explicit template instantiation
    template DualCheckMateSearcher<HashEffectState,DominanceTable,LibertyEstimator,PieceCost>;
    template DualCheckMateSearcher<HashEffectState,DominanceTable,NullEstimator,NullCost>;

    // TODO: SimpleCheckHashTable は test と checkstat しか使ってないはずなので，
    // コンパイル時間節約のために移動して良い
    template DualCheckMateSearcher<HashEffectState,SimpleCheckHashTable,LibertyEstimator,PieceCost>;
    template DualCheckMateSearcher<HashEffectState,SimpleCheckHashTable,NullEstimator,NullCost>;
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
