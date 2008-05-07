/* generateCategoryMoves.cc
 */
#include "osl/category/analyzer/generateCategoryMoves.h"
#include "osl/category/analyzer/probOfEachCategory.h"
#include "osl/category/categoryListUtil.h"
#include "osl/category/standardMoveGenerator.h"
#include "osl/category/categoryUtil.h"

namespace osl
{
  namespace category
  {
    namespace analyzer
    {
      template void GenerateCategoryMoves::
      generateAndSet<StandardMoveGenerator>(const CategoryEnv&, CategoryMoveVector&);
      template void GenerateCategoryMoves::
      generateAndSetDetailed<StandardMoveGenerator>(const CategoryEnv&, CategoryMoveVector&);
    } // namespace analyzer
  } // namespace category
} // namespace osl

struct osl::category::analyzer::GenerateCategoryMoves::Helper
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

struct osl::category::analyzer::GenerateCategoryMoves::DetailFinder
  : public osl::category::analyzer::ProbOfEachCategory::CallBack
{
  const int expected;
  std::string match;
  explicit DetailFinder(int e) : expected(e)
  {
  }
  ~DetailFinder();
  
  void found(const char *name, int prob)
  {
    if (prob == expected)
      match = name;
  }
  void notFound(const char *)
  {
  }
};

osl::category::analyzer::GenerateCategoryMoves::
DetailFinder::~DetailFinder()
{
}

template <class Categories>
void osl::category::analyzer::
GenerateCategoryMoves::generateAndSetDetailed(const CategoryEnv& env, CategoryMoveVector& out)
{
  // NOTE: inefficient
  CategoryMoveVector rough;
  generateAndSet<Categories>(env, rough);
  for (CategoryMoveVector::const_iterator p=rough.begin(); p!=rough.end(); ++p)
  {
    const std::string category = p->category;
    if (category == "Pass")	// FIXME
    {
      out.push_front(CategoryMoves(p->moves, category));
      continue;
    }
    for (MoveLogProbVector::const_iterator q=p->moves.begin();
	 q!=p->moves.end(); ++q)
    {
      DetailFinder callback(q->getLogProb());
      ProbOfEachCategory analyzer(env, q->getMove(), &callback);
      analyzer.analyze(StandardMoveGenerator());
      
      const std::string detailed = (category == callback.match) 
	? category : category + callback.match;
      CategoryMoveVector::iterator target = out.end();
      for (CategoryMoveVector::iterator r=out.begin(); r!=out.end(); ++r)
      {
	if (r->category == detailed)
	{
	  target = r;
	  break;
	}
      }
      if (target == out.end())
      {
	out.push_front(CategoryMoves(MoveLogProbVector(), detailed));
	target = out.begin();
      }
      target->moves.push_back(*q);
    }
  }
  out.reverse();
}

template <class Categories>
void osl::category::analyzer::
GenerateCategoryMoves::generateAndSet(const CategoryEnv& env, CategoryMoveVector& vector)
{
  vector.clear();
  Helper out = { &vector };
  CategoryListUtil::forEachCategory(Categories(), env, out);
  vector.reverse();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
