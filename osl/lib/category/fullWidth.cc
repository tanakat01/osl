/* fullWidth.cc
 */

#include "osl/category/fullWidth.h"
#include "osl/search/realizationProbability.h"

namespace osl
{
  namespace category
  {
    const FixedValueTable 
    FullWidth::probTable(search::FullWidthMoveProbability::defaultProb);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
