#include "osl/trace.h"
OSL_TRACE;

/* fWMoveGen.cc
 */
#include "osl/category/fWMoveGen.h"
#include "osl/category/categoryListUtil.h"
#include "osl/category/categoryListUtil.tcc"
#include "osl/category/classify.tcc"
#include "osl/numEffectState.h"

namespace osl
{
  // explicit instantiation
  template void CategoryListUtil::
  gatherAllMoves<FWMoveGen>(const CategoryEnv&, MoveLogProbSet&);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
