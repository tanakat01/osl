/* classify.h
 */
#ifndef _CLASSIFY_H
#define _CLASSIFY_H

#include "osl/category/categoryList.h"
#include "osl/category/categoryUtil.h"
#include "osl/category/categoryTraits.h"
#include "osl/generateAllMoves.h"
#include "osl/storeMoveAction.h"
#include <boost/static_assert.hpp>
#include <algorithm>
#include <cassert>

namespace osl
{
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
      static void generate(const CategoryEnv& env, MoveLogProbVector& out)
      {
	MoveVector moves;
	StoreMoveAction store(moves);
	GenerateAllMoves<BitSimpleState,StoreMoveAction>::
	  generateMoves(env.state->getTurn(),*env.state, store);
	for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
	{
	  const int max = env.limit+1;
	  const int prob = getMinProb(SubCategories(), env, *p, max);
	  assert(prob);
	  if (prob < max)
	    out.push_back(*p,prob);
	}
      }
      /** 最初に見付かったカテゴリの最小値を返す */
      template <class Head, class Tail>
      static int getProb(CategoryList<Head,Tail>, 
			 const CategoryEnv& env, Move m, int cur)
      {
	if (MinProb<Head>::minProb() < cur)
	{
	  const std::pair<bool,int> r = CategoryUtil<Head>::getProbIf(env,m);
	  if (r.first)
	    return r.second;
	  // fall thru
	}
	return getProb(Tail(), env, m, cur);
      }
      template <class Head>
      static int getProb(CategoryList<Head,NullCategory>, 
			 const CategoryEnv& env, Move m, int cur)
      {
	if (MinProb<Head>::minProb() < cur)
	{
	  const std::pair<bool,int> r = CategoryUtil<Head>::getProbIf(env,m);
	  if (r.first)
	    return r.second;
	}
	return cur;
      }
      /** 全てのカテゴリの中の最小値を返す */
      template <class Head, class Tail>
      static int getMinProb(CategoryList<Head,Tail>, 
			 const CategoryEnv& env, Move m, int cur)
      {
	if (MinProb<Head>::minProb() < cur)
	{
	  const std::pair<bool,int> r = CategoryUtil<Head>::getProbIf(env,m);
	  if (r.first)
	    return getProb(Tail(), env, m, std::min(cur,r.second));
	  // fall thru
	}
	return getProb(Tail(), env, m, cur);
      }
      template <class Head>
      static int getMinProb(CategoryList<Head,NullCategory>, 
			 const CategoryEnv& env, Move m, int cur)
      {
	if (MinProb<Head>::minProb() < cur)
	{
	  const std::pair<bool,int> r = CategoryUtil<Head>::getProbIf(env,m);
	  if (r.first)
	    return std::min(cur,r.second);
	}
	return cur;
      }
    };
  }
}


#endif /* _CLASSIFY_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
