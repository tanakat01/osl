/* oracleProver.cc
 */
#include "osl/checkmate/oracleProver.h"
#include "osl/checkmate/oracleProver.tcc"
#include "osl/hashEffectState.h"

namespace osl
{
  // explicit template instantiation
  template checkmate::OracleProver<BLACK,HashEffectState>;
  template checkmate::OracleProver<WHITE,HashEffectState>;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
