/* dualCheckMateSearcher.cc
 */
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/checkmate/dualCheckMateSearcher.tcc"
#include "osl/checkmate/checkmateSearcher.tcc"
#include "osl/checkmate/oracleProver.tcc"
#include "osl/checkmate/simpleCheckHashTable.h"
#include "osl/checkmate/dominanceTable.h"
#include "osl/hashEffectState.h"

namespace osl
{
  namespace checkmate
  {
    // explicit template instantiation
    template DualCheckMateSearcher<HashEffectState,SimpleCheckHashTable>;
    bool DualCheckMateSearcher<HashEffectState,SimpleCheckHashTable>::isWinningState<BLACK>(int, HashEffectState&, Move&, int);
    bool DualCheckMateSearcher<HashEffectState,SimpleCheckHashTable>::isWinningState<WHITE>(int, HashEffectState&, Move&, int);
    bool DualCheckMateSearcher<HashEffectState,SimpleCheckHashTable>::isLosingState<BLACK>(int, HashEffectState&,  Move,  int);
    bool DualCheckMateSearcher<HashEffectState,SimpleCheckHashTable>::isLosingState<WHITE>(int, HashEffectState&,  Move,  int);
  
    template DualCheckMateSearcher<HashEffectState,DominanceTable>;
    bool DualCheckMateSearcher<HashEffectState,DominanceTable>::isWinningState<BLACK>(int, HashEffectState&, Move&, int);
    bool DualCheckMateSearcher<HashEffectState,DominanceTable>::isWinningState<WHITE>(int, HashEffectState&, Move&, int);
    bool DualCheckMateSearcher<HashEffectState,DominanceTable>::isLosingState<BLACK>(int, HashEffectState&,  Move , int);
    bool DualCheckMateSearcher<HashEffectState,DominanceTable>::isLosingState<WHITE>(int, HashEffectState&,  Move , int);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
