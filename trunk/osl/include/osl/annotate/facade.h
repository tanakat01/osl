/* facade.h
 */
#ifndef OSL_ANNOTATE_FACADE_H
#define OSL_ANNOTATE_FACADE_H

#include "osl/state/numEffectState.h"
#include "osl/stl/vector.h"
#include <string>

namespace osl
{
  namespace annotate
  {
    bool match(const NumEffectState& src, const vector<Move>& moves,
	       int last_move,
	       std::string& japanese_euc, std::string& english);
  }
}

#endif /* OSL_ANNOTATE_FACADE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
