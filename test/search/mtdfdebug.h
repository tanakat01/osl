/* mtdfdebug.h
 */
#ifndef _MTDFDEBUG_H
#define _MTDFDEBUG_H

#include "osl/search/mtdf.h"
#include "osl/evalHashEffectState.h"
#include "osl/category/fWMoveGen.h"

/**
 * @file
 * テストで使うMTDFをinstantiate する
 */

namespace osl
{
  class SimpleHashTable;
  
  typedef MTDF<EvalHashEffectState,FWMoveGen,void,MtdfRecorder,
	       FullWidthMoveProbability> Mtdf;
  typedef MTDF<EvalHashEffectState,FWMoveGen,
	       SimpleHashTable,MtdfRecorder,FullWidthMoveProbability> MtdfWithTable;
    
} // namespace osl

#endif /* _MTDFDEBUG_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
