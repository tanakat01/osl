/* standardMoveGenerator.cc
 */
#include "osl/category/standardMoveGenerator.h"
#include "osl/category/categoryListUtil.h"
#include "osl/category/categoryListUtil.tcc"
#include "osl/category/classify.tcc"
#include "osl/category/probTable.tcc"
#include "osl/numEffectState.h"

namespace osl
{
  namespace category
  {
    // explicit instantiation
    template void CategoryListUtil::
    gatherAllMoves<StandardMoveGenerator>(const CategoryEnv&, MoveLogProbSet&);

  } // namespace category
} // namespace category

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
