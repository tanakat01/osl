/* categoryListUtil.h
 */
#ifndef _CATEGORYLISTUTIL_H
#define _CATEGORYLISTUTIL_H
#include "osl/category/categoryConcept.h"
#include "osl/category/categoryList.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/categoryEnv.h"
#include "osl/category/categoryFlags.h"
#include "osl/container/moveLogProbVector.h"
#include "osl/effect_util/effectUtil.h"

namespace osl
{
  namespace container
  {
    class MoveLogProbVector;
    class MoveLogProbSet;
    class MoveStack;
  }
  namespace category
  {
    using namespace container;
    struct CategoryListUtil
    {
    public:
      /**
       * 複数のカテゴリを順に試す dispatcher
       * @return cut が起こったかどうか
       * @param State 標準的なカテゴリでは effect_state が必要 eval, hash は不要
       */
      template <typename Head, typename Tail, typename Function>
      static bool forEachCategory(CategoryList<Head,Tail>, 
				  const CategoryEnv& env, Function f);
      /**
       * CategoryList の最後の場合
       */
      template <typename Function>
      static bool forEachCategory(NullCategory, const CategoryEnv&, Function)
      {
	return false;
      }
      /**
       * 複数のカテゴリを順に試す dispatcher
       * 使ったかどうかを覚えておくバージョン
       */
      template <typename Head, typename Tail, typename Function>
      static bool forEachCategory(CategoryList<Head,Tail>, 
				  const CategoryEnv& env, Function f,
				  CategoryFlags& flags, size_t cur=0);      
      template <typename Function>
      static bool forEachCategory(NullCategory, 
				  const CategoryEnv& env, Function f,
				  CategoryFlags& flags, size_t cur)
      {
	return false;
      }

      /**
       * 全てのカテゴリの手を生成し out に貯める
       */
      template <typename Categories>
      static void gatherAllMoves(const CategoryEnv& env, MoveLogProbSet& out);
    private:
      /**
       * 一つのカテゴリの手を試す
       * @return 次のカテゴリを試す必要があるかどうか
       */
      template <typename Category, typename Function>
      static bool useOneCategory(const CategoryEnv& env, Function f)
      {
	if (category::MinProb<Category>::minProb() > env.limit)
	  return true;

	MoveLogProbVector moves;
	generate<Category>(env, moves);
      
	const bool tryNext = f.template operator()<Category::isKingEscape>
	  (Category::getName(), moves);

	return tryNext;
      }
      /** 
       * Generator を使って out に指手を作る。
       */
      template <class Generator>
      static void generate(const CategoryEnv&, MoveLogProbVector& out);
    };

    template <typename Head, typename Tail, typename Function>
    bool CategoryListUtil::forEachCategory(CategoryList<Head,Tail>, 
					   const CategoryEnv& env, Function f)
    {
      const bool tryNext = 
	useOneCategory<Head,Function>(env, f);
      if (! tryNext)
	return true;
      // もし王手がかかっていたら他のカテゴリーは試してもしょうがない
      if (Head::isKingEscape 
	  && EffectUtil::isKingInCheck(env.state->getTurn(), *env.state))
	return false;
      
      return forEachCategory(Tail(), env, f);
    }

    template <typename Head, typename Tail, typename Function>
    bool CategoryListUtil::forEachCategory(CategoryList<Head,Tail>, 
					   const CategoryEnv& env, Function f,
					   CategoryFlags& flags, size_t cur)
    {
      if (! flags.isSet(cur))
      {
	flags.set(cur);
	const bool tryNext = 
	  useOneCategory<Head,Function>(env, f);
	if (! tryNext)
	  return true;
      }

      // もし王手がかかっていたら他のカテゴリーは試してもしょうがない
      if (Head::isKingEscape
	  && EffectUtil::isKingInCheck(env.state->getTurn(), *env.state))
	return false;

      return forEachCategory(Tail(), env, f, flags, cur+1);
    }
    
  } // namespace category
  using category::CategoryListUtil;
} // namespace osl

#endif /* _CATEGORYLISTUTIL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
