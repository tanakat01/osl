#include "osl/search/quiescenceSearch.h"
#include "osl/search/quiescenceSearch.tcc"
#include "osl/numEffectState.h"
#include "osl/compositEval.h"

namespace osl
{
  template class search::QuiescenceSearch<NumEffectState,PieceEval>;
  template class search::QuiescenceSearch<NumEffectState,CompositEval>;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
