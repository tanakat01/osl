/* mtdfdebug.cc
 */
#include "mtdfdebug.h"
#include "osl/search/mtdf.tcc"
#include "osl/search/simpleHashTable.h"
#include <iostream>

namespace osl
{
  // explicit instantiation
  template MTDF<EvalHashEffectState,FWMoveGen,void,SearchRecorder,
		FullWidthMoveProbability>;
  template MTDF<EvalHashEffectState,FWMoveGen,
		SimpleHashTable,SearchRecorder,FullWidthMoveProbability>;
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
