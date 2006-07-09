/* knight.cc
 */
#include "osl/category/knight.h"
#include "osl/category/probTableDefine.h"

namespace osl
{
  namespace category
  {
    DEF_CATEGORY_TABLE(FixedValueTable, KnightDoubleAttack);
    DEF_CATEGORY_TABLE(FixedValueTable, KnightToAttack);
    DEF_CATEGORY_TABLE(FixedValueTable, JoiningKnights);
    DEF_CATEGORY_TABLE(FixedValueTable, KnightAttackYagura);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
