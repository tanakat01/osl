/* categoryListUtil.h
 */
#ifndef _CATEGORYLISTUTIL_H
#define _CATEGORYLISTUTIL_H
#include "osl/category/categoryConcept.h"
#include "osl/category/categoryList.h"
#include "osl/category/categoryTraits.h"
#include "osl/loki.h"

namespace osl
{
  class MoveLogProbVector;
  class MoveLogProbSet;
  class MoveStack;

  namespace category
  {
    struct CategoryListUtil
    {
    public:
      /**
       * 複数のカテゴリを順に試す dispatcher
       * @return cut が起こった(もしくは王手回避)かどうか
       * @param State 標準的なカテゴリでは effect_state が必要 eval, hash は不要
       */
      template <typename Head, typename Tail, typename State, typename Function>
      static bool forEachCategory(CategoryList<Head,Tail>, const State& state,
				  const MoveStack& history, 
				  int limit, Function f)
      {
	const bool tryNext = 
	  useOneCategory(Head(), state, history, limit, f);
	if (! tryNext)
	  return true;

	return forEachCategory(Tail(), state, history, limit, f);
      }
      /**
       * CategoryList の最後の場合
       */
      template <typename State, typename Function>
      static bool forEachCategory(NullCategory, const State&,
				  const MoveStack&, int, Function)
      {
	return false;
      }
      /**
       * 全てのカテゴリの手を生成し out に貯める
       */
      template <typename Categories, typename State>
      static void gatherAllMoves(Categories, const State& state, const MoveStack&,
				 int limit, MoveLogProbSet& out);
    private:
      /**
       * 一つのカテゴリの手を試す
       * @return 次のカテゴリを試す必要があるかどうか
       */
      template <typename Category, typename State, typename Function>
      static bool useOneCategory(Category, const State& state, const MoveStack& history,
				 int limit, Function f)
      {
	if (category::MinProb<Category>::minProb() >= limit)
	  return true;
	MoveLogProbVector moves;
	generate<Category,State>(state, moves, history, limit);
	if (moves.size() == 0)
	  return true;
      
	const bool tryNext = f(Category::getName(), moves);
	// もし王手がかかっていたら他のカテゴリーは試してもしょうがない
	return (! category::CategoryTraits<Category>::cutIfGenerate) 
	  && tryNext;
      }
      /** 
       * Generator を使って out に指手を作る。
       */
      template <class Generator, class State>
      static void generate(const State& state, MoveLogProbVector& out, 
			   const MoveStack& history, int limit);
    };
  } // namespace category
  using category::CategoryListUtil;
} // namespace osl

#endif /* _CATEGORYLISTUTIL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
