/* categoryListUtil.tcc
 */
#ifndef _CATEGORYLISTUTIL_TCC
#define _CATEGORYLISTUTIL_TCC

#include "osl/category/categoryListUtil.h"
#include "osl/category/categoryUtil.h"
#include "osl/moveLogProbSet.h"

namespace osl
{
  namespace category
  {
    struct CategoryListUtilGatherAll
    {
      MoveLogProbSet *out;
      CategoryListUtilGatherAll(MoveLogProbSet *o)
	: out(o)
      {
      }
      bool operator()(const char */*categoryName*/,
		      const MoveLogProbVector& moves)
      {
	for(MoveLogProbVector::const_iterator p=moves.begin(); 
	    p!=moves.end(); ++p)
	{
	  out->assignIfBetter(*p);
	}
	return true;
      }
    };
  } // namespace category
} // namespace osl

template <typename Categories, typename State>
void osl::category::CategoryListUtil::
gatherAllMoves(Categories cl, const State& state, 
	       const MoveStack& history, int limit, MoveLogProbSet& out)
{
  forEachCategory(cl, state, history, limit, 
		  CategoryListUtilGatherAll(&out));
  
}

template <class Generator, class State>
void osl::category::CategoryListUtil::
generate(const State& state, MoveLogProbVector& out, 
	 const MoveStack& history, int limit)
{
  boost::function_requires<category::CategoryConcept<Generator> >();
  const category::CategoryEnv env(&state, limit, &history);
  category::CategoryUtil<Generator>::generate(env, out);
}

#endif /* _CATEGORYLISTUTIL_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
