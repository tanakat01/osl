/* oracleDisprover.cc
 */
#include "osl/checkmate/oracleDisprover.h"
#include "osl/checkmate/oracleDisprover.tcc"
#include "osl/checkmate/simpleCheckHashTable.h"
#include "osl/checkmate/dominanceTable.h"
#include "osl/hashEffectState.h"

namespace osl
{
  namespace checkmate
  {
    // explicit template instantiation
    template class OracleDisprover<HashEffectState,SimpleCheckHashTable>;
    template class OracleDisprover<HashEffectState,DominanceTable>;
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
