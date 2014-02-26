/* facade.h
 */
#ifndef OSL_ANNOTATE_FACADE_H
#define OSL_ANNOTATE_FACADE_H

#include "osl/annotate/analysesResult.h"
#include "osl/state/numEffectState.h"
#include "osl/stl/vector.h"

namespace osl
{
  namespace annotate
  {
    void analyze(const NumEffectState& src, const vector<Move>& moves,
		 int last_move,
		 AnalysesResult&);
  }
}

#endif /* OSL_ANNOTATE_FACADE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
