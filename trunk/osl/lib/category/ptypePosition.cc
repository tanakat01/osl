#include "osl/trace.h"
OSL_TRACE;

/* ptypePosition.cc
 */
#include "osl/category/ptypePosition.h"
#include "osl/category/probTable.tcc"
#include <fstream>
#include <stdexcept>

namespace osl
{
  namespace category
  {
    DEF_CATEGORY_TABLE_IP(PtypePositionTable, PtypePosition);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
