#include "osl/search/quiescenceSearch.h"
#include "osl/search/quiescenceSearch.tcc"
#include "osl/numEffectState.h"
#include "osl/compositEval.h"

namespace osl
{
  template class QuiescenceSearch<NumEffectState,PieceEval>;
  template class QuiescenceSearch<NumEffectState,CompositEval>;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
