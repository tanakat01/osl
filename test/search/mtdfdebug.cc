/* mtdfdebug.cc
 */
#include "mtdfdebug.h"
#include "osl/search/mtdf.tcc"
#include "osl/search/nullWindowSearch.tcc"
#include "osl/search/simpleHashTable.h"

namespace osl
{
  // explicit instantiation
  template class MTDF<EvalHashEffectState,FWMoveGen,SimpleHashTable,
		      SearchRecorder,FullWidthMoveProbability>;
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
