/* mtdfdebug.h
 */
#ifndef _MTDFDEBUG_H
#define _MTDFDEBUG_H

#include "osl/search/mtdf.h"
#include "osl/search/simpleHashTable.h"
#include "osl/state/evalHashEffectState.h"
#include "osl/category/fWMoveGen.h"

/**
 * @file
 * テストで使うMTDFをinstantiate する
 */
namespace osl
{
  typedef MTDF<EvalHashEffectState,FWMoveGen,SimpleHashTable,
	       SearchRecorder,FullWidthMoveProbability> Mtdf;
} // namespace osl

#endif /* _MTDFDEBUG_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
