/* promote.h
 */
#ifndef _CATEGORY_PROMOTE_H
#define _CATEGORY_PROMOTE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/probTable.h"

namespace osl
{
  namespace category
  {
    /**
     * 普通の promote
     *
     * capture の後で確率をはかっているので，移動先は空白が前提
     */
    struct Promote : public StandardProbabilityCategory
    {
      static Interpolator<PieceValueTable> probTable;
      static const char *getName() { return "Promote"; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	return getPromoteMask(move) 
	  && (env.state->getPieceOnBoard(getTo(move)) == PIECE_EMPTY);
      }
    };

  } // namespace category
} // namespace osl

#endif /* _CATEGORY_PROMOTE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
