/* categoryUtil.h
 */
#ifndef _CATEGORYUTIL_H
#define _CATEGORYUTIL_H

#include "osl/move.h"
#include "osl/moveVector.h"
#include "osl/moveLogProbVector.h"
#include "osl/loki.h"
#include <utility>

namespace osl
{
  namespace category
  {
    template <class Category> 
    struct CategoryUtil
    {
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
      /**
       * 指手 m が Category に含まれているかどうかと，含まれている場合の
       * 確率を同時に調べる．
       * 同時に調べるのは一部のカテゴリでの計算を効率化するため
       */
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
	// no need to sort here
      }
    public:
      /**
       * カテゴリ Category に指手を生成させる
       */
      static void generate(const CategoryEnv& env, MoveLogProbVector& out)
      {
	generate(env, out, Int2Type<Category::probType>());
      }
    };
  } // namespace category
} // namespace osl


#endif /* _CATEGORYUTIL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
