#include "osl/trace.h"
OSL_TRACE;

/* categoryUtil.cc
 */
#include "osl/category/categoryUtil.h"

bool osl::category::CategoryUtilDebug::
dontHavePawnCheckmate(const CategoryEnv& env, MoveLogProbVector& out)
{
  typedef move_classifier::PlayerMoveAdaptor<move_classifier::PawnDropCheckmate>
    PawnDropCheckmate_t;
  for (MoveLogProbVector::const_iterator p=out.begin(); p!=out.end(); ++p)
  {
    if (PawnDropCheckmate_t::isMember(*env.state, p->getMove()))
      return false;
  }
  return true;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
