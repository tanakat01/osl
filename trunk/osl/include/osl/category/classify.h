/* classify.h
 */
#ifndef _CLASSIFY_H
#define _CLASSIFY_H

#include "osl/category/categoryList.h"
#include "osl/category/categoryTraits.h"
#include <boost/static_assert.hpp>

namespace osl
{
  class MoveLogProbVector;
  namespace category
  {
    /**
     * 一度全ての指手を作ってから分類する
     */
    template <class SubCategories>
    struct Classify
    {
      BOOST_STATIC_ASSERT(IsCategoryList<SubCategories>::isCategoryList);

      static const ProbabilityType probType = SPECIAL;
      static int minProb() { return 0; }
      static const char *getName() { return "classify"; }
      static void generate(const CategoryEnv& env, MoveLogProbVector& out);
      /** 最初に見付かったカテゴリの最小値を返す */
      template <class Head, class Tail>
      static int getProb(CategoryList<Head,Tail>, 
			 const CategoryEnv& env, Move m, int cur);
      template <class Head>
      static int getProb(CategoryList<Head,NullCategory>, 
			 const CategoryEnv& env, Move m, int cur);
      /** 全てのカテゴリの中の最小値を返す */
      template <class Head, class Tail>
      static int getMinProb(CategoryList<Head,Tail>, 
			    const CategoryEnv& env, Move m, int cur);
      template <class Head>
      static int getMinProb(CategoryList<Head,NullCategory>, 
			    const CategoryEnv& env, Move m, int cur);
    };
  }
}


#endif /* _CLASSIFY_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
