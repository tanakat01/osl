/* fWMoveGen.cc
 */
#include "osl/category/fWMoveGen.h"
#include "osl/moveGeneratorUtil.h"
#include "osl/moveGeneratorUtil.tcc"
#include "osl/numEffectState.h"

namespace osl
{
  // explicit instantiation
  template void MoveGeneratorUtil::
  gatherAllMoves(FWMoveGen, const NumEffectState& state, 
		 const MoveStack&, int limit, MoveLogProbSet& out);
						  
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
