#include "osl/trace.h"
OSL_TRACE;

/* pawn.cc
 */
#include "osl/category/pawn.h"

namespace osl
{
  namespace category
  {
    DEF_CATEGORY_TABLE(FixedValueTable, JoiningPawns);
    DEF_CATEGORY_TABLE(FixedValueTable, DropAfterOpposingPawn);
    DEF_CATEGORY_TABLE(FixedValueTable, ImmediateAntiPawnPromotion);
    DEF_CATEGORY_TABLE(FixedValueTable, SideAttack);
    DEF_CATEGORY_TABLE(FixedValueTable, SideAttackDrop);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
