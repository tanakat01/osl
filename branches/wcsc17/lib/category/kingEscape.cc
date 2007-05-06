/* kingEscape.cc
 */
#include "osl/category/kingEscape.h"
#include "osl/category/probTableDefine.h"

namespace osl
{
  namespace category
  {
    DEF_CATEGORY_TABLE_IP(PieceValueTable, KingEscape);
    DEF_CATEGORY_TABLE(FixedValueTable, EnteringKing);
    DEF_CATEGORY_TABLE_IP(PieceValueTable, DirectDefenseToKing8);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
