/* evalStagePair.h
 */
#ifndef _EVALSTAGEPAIR_H
#define _EVALSTAGEPAIR_H

#include "osl/eval/experimental/midgame.h"
#include "osl/misc/carray.h"
namespace osl
{
  namespace eval
  {
    namespace experimental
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
