/* fWMoveGen.cc
 */
#include "osl/category/fWMoveGen.h"
#include "osl/category/categoryListUtil.h"
#include "osl/category/categoryListUtil.tcc"
#include "osl/category/classify.tcc"
#include "osl/state/numEffectState.h"
#include "osl/container/searchMoveSet.h"

namespace osl
{
  // explicit instantiation
  template void CategoryListUtil::
  gatherAllMoves<FWMoveGen>(const CategoryEnv&, MoveLogProbSet&);
  template void CategoryListUtil::
  gatherAllMoves<FWMoveGen>(const CategoryEnv&, SearchMoveSet&);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
