/* majorPiece.cc
 */
#include "osl/category/majorPiece.h"
#include "osl/category/probTableDefine.h"

namespace osl
{
  namespace category
  {
    DEF_CATEGORY_TABLE(FixedValueTable, SafeDropMajorPiece);
    DEF_CATEGORY_TABLE(FixedValueTable, PrepareRookPromotion);
    DEF_CATEGORY_TABLE(FixedValueTable, RookAddPawnSupport);
    DEF_CATEGORY_TABLE(FixedValueTable, OpenAttack);
    DEF_CATEGORY_TABLE(FixedValueTable, RookAddLanceSupport);
    DEF_CATEGORY_TABLE(FixedValueTable, ForcePawnAdvanceOnRook);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
