/* categoryMoveVector.cc
 */
#include "osl/category/analyzer/categoryMoveVector.h"
#include "osl/category/categoryListUtil.h"
#include "osl/category/standardMoveGenerator.h"

namespace osl
{
  namespace category
  {
    namespace analyzer
    {
      template void CategoryMoveVector::
      generateAndSet<StandardMoveGenerator>(const CategoryEnv&);
    } // namespace analyzer
  } // namespace category
} // namespace osl

struct osl::category::analyzer::CategoryMoveVector::Helper
{
  CategoryMoveVector *out;
  template <bool is_king_escape>
  bool operator()(const char *category_name,
		  const MoveLogProbVector& moves)
  {
    if (! moves.empty())
    {
      out->push_front(CategoryMoves(moves, category_name));
      // is_king_escape で指手があればそれ以降のカテゴリは不要
      return ! is_king_escape;	
    }
    return true;
  }
};

osl::category::analyzer::
CategoryMoves::CategoryMoves(const MoveLogProbVector& v, const char *n)
  : moves(v), category(n)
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

template <class Categories>
void osl::category::analyzer::
CategoryMoveVector::generateAndSet(const CategoryEnv& env)
{
  clear();
  Helper out = { this };
  CategoryListUtil::forEachCategory(Categories(), env, out);
  reverse();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
