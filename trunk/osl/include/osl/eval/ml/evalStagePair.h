/* evalStagePair.h
 */
#ifndef _EVALSTAGEPAIR_H
#define _EVALSTAGEPAIR_H

#include "osl/eval/ml/midgame.h"
#include "osl/misc/carray.h"
namespace osl
{
  namespace eval
  {
    namespace ml
    {
      typedef CArray<CArray<int,EvalStages>,2> EvalStagePair;
      typedef CArray<CArray<int,2>,EvalStages> PairEvalStage;
    }
  }
}

#endif /* _EVALSTAGEPAIR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
