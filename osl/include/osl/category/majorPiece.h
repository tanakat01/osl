#ifndef OSL_CATEGORY_MAJOR_PIECE_H
#define OSL_CATEGORY_MAJOR_PIECE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/probTable.h"
#include "osl/container/moveStack.h"
#include "osl/move_action/store.h"
#include "osl/move_generator/safeDropMajorPiece.h"

namespace osl
{
  namespace category
  {
    struct SafeDropMajorPiece : public FixedProbabilityCategory
    {
      static FixedValueTable probTable; // 321
      static const char *getName() { return "SafeDropMajorPiece"; }
      static void generate(const CategoryEnv& env, MoveVector& out) {
	move_action::Store store(out);
	if (env.state->getTurn() == BLACK)
	  move_generator::SafeDropMajorPiece<BLACK>::generate(*env.state, store);
	else
	  move_generator::SafeDropMajorPiece<WHITE>::generate(*env.state, store);
      }
    };
  }
}

#endif // OSL_CATEGORY_MAJOR_PIECE_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
