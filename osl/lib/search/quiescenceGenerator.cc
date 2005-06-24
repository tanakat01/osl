/* quiescenceGenerator.cc
 */
#include "osl/search/quiescenceGenerator.h"
#include "osl/search/quiescenceGenerator.tcc"

namespace osl
{
  namespace search
  {
    template class QuiescenceGenerator<BLACK>;
    template class QuiescenceGenerator<WHITE>;
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
