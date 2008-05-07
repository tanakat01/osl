/* categoryMoveVector.cc
 */
#include "osl/category/analyzer/categoryMoveVector.h"

osl::category::analyzer::
CategoryMoves::CategoryMoves(const MoveLogProbVector& v, const std::string& n)
  : moves(v), category(n)
{
}
osl::category::analyzer::
CategoryMoves::~CategoryMoves()
{
}

osl::category::analyzer::
CategoryMoveVector::CategoryMoveVector()
{
}

osl::category::analyzer::
CategoryMoveVector::~CategoryMoveVector()
{
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
