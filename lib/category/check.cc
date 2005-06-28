/* check.cc
 */
#include "osl/category/check.h"
#include "osl/move_action/safeFilter.h"
#include "osl/move_generator/addEffect.tcc"
#include "osl/move_generator/open.tcc"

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
