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
    template OracleDisprover<HashEffectState,SimpleCheckHashTable>;
    template OracleDisprover<HashEffectState,DominanceTable>;
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
