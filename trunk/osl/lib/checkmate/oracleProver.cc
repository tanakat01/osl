/* oracleProver.cc
 */
#include "osl/checkmate/oracleProver.h"
#include "osl/checkmate/oracleProver.tcc"
#include "osl/checkmate/simpleCheckHashTable.h"
#include "osl/checkmate/dominanceTable.h"
#include "osl/state/hashEffectState.h"

namespace osl
{
  namespace checkmate
  {
    // explicit template instantiation
#ifdef CHECKMATE_TABLE_ALL
    template class OracleProver<SimpleCheckHashTable>;
#endif
    template class OracleProver<DominanceTable>;
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
