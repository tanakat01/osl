/* dualCheckMateSearcher.cc
 */
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/checkmate/dualCheckMateSearcher.tcc"
#include "osl/checkmate/checkmateSearcher.tcc"
#include "osl/hashEffectState.h"

namespace osl
{
  // explicit template instantiation
  template DualCheckMateSearcher<HashEffectState>;
  bool DualCheckMateSearcher<HashEffectState>::isWinningState<BLACK>(int, HashEffectState&, Move&);
  bool DualCheckMateSearcher<HashEffectState>::isWinningState<WHITE>(int, HashEffectState&, Move&);
  bool DualCheckMateSearcher<HashEffectState>::isLosingState<BLACK>(int, HashEffectState&);
  bool DualCheckMateSearcher<HashEffectState>::isLosingState<WHITE>(int, HashEffectState&);
  

}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
