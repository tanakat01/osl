/* probOfEachCategory.h
 */
#ifndef CATEGORY_PROBOFEACHCATEGORY_H
#define CATEGORY_PROBOFEACHCATEGORY_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryList.h"
#include "osl/container/moveLogProbVector.h"
#include "osl/eval/pieceEval.h"
#include <iosfwd>
namespace osl
{
  namespace category
  {
    template <class T> class Classify;
    template <class T> class CategoryUtil;
    namespace analyzer
    {
      /**
       * 指手に対して各カテゴリがどの確率を付けたかを調べる
       */
      class ProbOfEachCategory
      {
      public:
	struct CallBack
	{
	  virtual ~CallBack() {}
	  virtual void found(const char *name, int prob){}
	  virtual void notFound(const char *name) {}
	};
      private:
	const CategoryEnv& env;
	Move target;
	CallBack *function;
	int pieceValue;
      public:
	ProbOfEachCategory(const CategoryEnv& e, Move t, CallBack *f)
	  : env(e), target(t), function(f)
	{
	  pieceValue = PieceEval::
	    computeDiffAfterMoveForRP(*env.state, t);
	}
	template <typename Head, typename Tail>
	void analyze(CategoryList<Head, Tail>);
      private:
	/**
	 * @return match
	 */
	template <typename Head>
	bool analyze(Head)
	{
	  MoveLogProbVector moves;
	  CategoryUtil<Head>::generate(env,moves);
	  for (size_t i=0; i<moves.size(); ++i)
	  {
	    if (moves[i].getMove() == target)
	    {
	      function->found(Head::getName(), moves[i].getLogProb());
	      return true;
	    }
	  }
	  function->notFound(Head::getName());
	  return false;
	}
	bool analyze(NullCategory)
	{
	  return false;
	}
	template <typename SubCategories>
	bool analyze(Classify<SubCategories>)
	{
	  analyzeClassify(SubCategories());
	  return true;
	}
	template <typename Head, typename Tail>
	void analyzeClassify(CategoryList<Head,Tail>)
	{
	  const std::pair<bool,int> r = 
	    CategoryUtil<Head>::getProbIf(env,target,pieceValue);
	  if (r.first)
	    function->found(Head::getName(), r.second);
	  else
	    function->notFound(Head::getName());
	  return analyzeClassify(Tail());
	}
	void analyzeClassify(NullCategory)
	{
	}
      public:
	struct Reporter : public ProbOfEachCategory::CallBack
	{
	  std::ostream& os;
	  bool verbose;
	  explicit Reporter(std::ostream&, bool verbose=false);
	  void found(const char *name, int prob);
	  void notFound(const char *name);
	};
      };

      template <typename Head, typename Tail>
      void ProbOfEachCategory::analyze(CategoryList<Head, Tail>)
      {
	const bool match = analyze(Head());
	if (Head::isKingEscape && match)
	  return;		// 王手の時は逃げる手だけ
	analyze(Tail());
      }
    } // namespace analyzer
  } // namespace category
} // namespace osl

#endif /* CATEGORY_PROBOFEACHCATEGORY_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
