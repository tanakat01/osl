/* categoryTraits.h
 */
#ifndef _CATEGORYTRAITS_H
#define _CATEGORYTRAITS_H

#include "osl/move.h"
#include "osl/moveVector.h"
#include "osl/moveLogProbVector.h"
#include "osl/loki.h"
#include <boost/static_assert.hpp>
#include <utility>
namespace osl
{
  namespace category
  {
    struct CategoryEnv;
    template <class T> struct CategoryTraits
    {
      /** 
       * "このカテゴリが指し手を生成したら、以降のカテゴリは試す必要が
       * 無い" と言うときに真。王手回避，詰将棋など．
       * default は false
       */
      static const bool cutIfGenerate = false;
    };
    enum ProbabilityType {
      /** 固定確率 */
      FIXED,
      /**
       * MoveVector を作ってから ProbTable.addProbability (と同じ
       * interface) で確率を付ける
       */
      STANDARD,
      /** 自力で確率を付ける */
      SPECIAL,
    };
    template <class Category> 
    struct CategoryUtil
    {
    private:
      static int minProb(Int2Type<FIXED>)
      {
	return Category::fixedProb();
      }
#if 0
      // gcc 3.3.1 or higher
      template <int T>
      static int minProb(Int2Type<T>)
      {
	return Category::minProb();
      }
#else
      // atodekesu
      static int minProb(Int2Type<STANDARD>)
      {
	return Category::minProb();
      }
      static int minProb(Int2Type<SPECIAL>)
      {
	return Category::minProb();
      }
#endif
    public:
      static int minProb()
      {
	return minProb(Int2Type<Category::probType>());
      }
    private:
      static std::pair<bool,int> getProbIf(const CategoryEnv& env, 
					   Move m, Int2Type<FIXED>)
      {
	if (Category::isInCategory(env, m))
	  return std::make_pair(true,Category::fixedProb());
	return std::make_pair(false,0);
      }
      static std::pair<bool,int> getProbIf(const CategoryEnv& env, 
					   Move m, Int2Type<STANDARD>)
      {
	if (Category::isInCategory(env, m))
	  return std::make_pair(true,Category::probTable.getProb(*env.state,m));
	return std::make_pair(false,0);
      }
      static std::pair<bool,int> getProbIf(const CategoryEnv& env, 
					   Move m, Int2Type<SPECIAL>)
      {
	return Category::getProbIf(env, m);
      }
    public:
      static std::pair<bool,int> getProbIf(const CategoryEnv& env, Move m)
      {
	return getProbIf(env, m, Int2Type<Category::probType>());
      }
    private:
      static void generate(const CategoryEnv& env, MoveLogProbVector& out,
		    Int2Type<SPECIAL>)
      {
	Category::generate(env, out);
	out.sortByProbability();
      }
      static void generate(const CategoryEnv& env, MoveLogProbVector& out,
		    Int2Type<STANDARD>)
      {
	MoveVector moves;
	Category::generate(env, moves);
	Category::probTable.addProbability(*env.state, moves, env.limit, out);
	out.sortByProbability();
      }
      static void generate(const CategoryEnv& env, MoveLogProbVector& out,
			   Int2Type<FIXED>)
      {
	assert(env.limit >= Category::fixedProb());
	MoveVector moves;
	Category::generate(env, moves);
	for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
	{
	  out.push_back(*p, Category::fixedProb());
	}
      }
    public:
      static void generate(const CategoryEnv& env, MoveLogProbVector& out)
      {
	generate(env, out, Int2Type<Category::probType>());
      }
    };
  }
}

#endif /* _CATEGORYTRAITS_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
