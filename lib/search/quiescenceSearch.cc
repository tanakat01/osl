#include "osl/search/quiescenceSearch.h"
#include "osl/search/quiescenceSearch.tcc"
#include "osl/compositEval.h"

namespace osl
{
  template class search::QuiescenceSearch<HashEffectState,PieceEval>;
  template class search::QuiescenceSearch<HashEffectState,CompositEval>;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
