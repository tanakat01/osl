#include "osl/search/quiescenceSearch.h"
#include "osl/search/quiescenceSearch.tcc"
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/compositEval.h"

namespace osl
{
  template class search::QuiescenceSearch<HashEffectState,PieceEval,DualCheckMateSearcher<HashEffectState> >;
  template class search::QuiescenceSearch<HashEffectState,CompositEval,DualCheckMateSearcher<HashEffectState> >;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
