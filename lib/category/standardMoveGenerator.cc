/* standardMoveGenerator.cc
 */
#include "osl/category/standardMoveGenerator.h"
#include "osl/moveGeneratorUtil.h"
#include "osl/moveGeneratorUtil.tcc"
#include "osl/numEffectState.h"

namespace osl
{
  // explicit instantiation
  template void MoveGeneratorUtil::
  gatherAllMoves(StandardMoveGenerator, const NumEffectState& state, 
		 const MoveStack&, int limit, MoveLogProbSet& out);
						  
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
