/* oracleProver.cc
 */
#include "osl/checkmate/oracleProver.h"
#include "osl/checkmate/oracleProver.tcc"
#include "osl/checkmate/checkHashTable.h"
#include "osl/hashEffectState.h"

namespace osl
{
  // explicit template instantiation
  template checkmate::OracleProver<HashEffectState,CheckHashTable>;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
