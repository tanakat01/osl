/* checkmateSearcherHolder.cc
 */
#include "osl/search/checkmateSearcherHolder.h"
#include "osl/search/checkmateSearcherHolder.tcc"
#include "osl/checkmate/dualCheckmateSearcher.h"

namespace osl
{
  template class search::CheckmateSearcherHolder<checkmate::DualCheckmateSearcher<> >;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
