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
  gatherAllMoves(FWMoveGen, const NumEffectState& state, 
		 const MoveStack&, int limit, MoveLogProbSet& out);
						  
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
