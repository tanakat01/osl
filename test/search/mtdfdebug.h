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
  namespace search
  {
    class SimpleHashTable;
  }
  
  typedef MTDF<EvalHashEffectState,FWMoveGen,void,SearchRecorder,
	       FullWidthMoveProbability> Mtdf;
  typedef MTDF<EvalHashEffectState,FWMoveGen,search::SimpleHashTable,
	       SearchRecorder,FullWidthMoveProbability> MtdfWithTable;
    
} // namespace osl

#endif /* _MTDFDEBUG_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
