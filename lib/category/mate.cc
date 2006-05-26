/* mate.cc
 */
#include "osl/category/mate.h"
#include "osl/category/probTableDefine.h"

namespace osl
{
  namespace category
  {
    DEF_CATEGORY_TABLE_IP(PieceValueTable, DirectAttackToKing8);
    DEF_CATEGORY_TABLE_IP(PieceValueTable, SlowApproach);
    DEF_CATEGORY_TABLE(FixedValueTable, DropPieceOnEscapeRoute);
    DEF_CATEGORY_TABLE(FixedValueTable, LureKingToBottom);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
