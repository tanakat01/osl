/* oracleProver.cc
 */
#include "osl/checkmate/oracleProver.h"
#include "osl/checkmate/oracleProver.tcc"
#include "osl/checkmate/simpleCheckHashTable.h"
#include "osl/checkmate/dominanceTable.h"
#include "osl/hashEffectState.h"

namespace osl
{
  namespace checkmate
  {
    // explicit template instantiation
    template class OracleProver<HashEffectState,SimpleCheckHashTable>;
    template class OracleProver<HashEffectState,DominanceTable>;
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
