/* check.cc
 */
#include "osl/category/check.h"
#include "osl/category/probTableDefine.h"
#include "osl/move_action/safeFilter.h"

namespace osl
{
  namespace category
  {
    DEF_CATEGORY_TABLE_IP(PieceValueTable, Check);
    DEF_CATEGORY_TABLE(FixedValueTable, EnoughEffectCheck);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
