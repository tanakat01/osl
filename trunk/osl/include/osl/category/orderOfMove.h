/* orderOfMove.h
 */
#ifndef _ORDEROFMOVE_H
#define _ORDEROFMOVE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryList.h"
#include "osl/category/classify.h"
#include "osl/pieceEval.h"
#include "osl/moveLogProbVector.h"
namespace osl
{
  namespace category
  {
    template <class T> class CategoryUtil;
    /**
     * 与えられた局面で指手が何番目に生成されるかを調べる
     */
    class OrderOfMove
    {
      const CategoryEnv& env;
      Move target;
    public:
      struct Output
      {
	int order;
	int generated;
	const char *name;
	Output() : order(0), generated(0), name(0)
	{
	}
	virtual ~Output()
	{
	}
	virtual void generatorOfEachMove(const char *n, const MoveLogProb&)
	{
	  name = n;		// 最後に代入 == target を作った人
	}
      };
    private:
      Output& out;
    public:
      OrderOfMove(const CategoryEnv& e, Move t, Output& o)
	: env(e), target(t), out(o)
      {
      }
      template <typename Head, typename Tail>
      MoveLogProb generate(CategoryList<Head, Tail>);
      MoveLogProb generate(NullCategory)
      {
	return MoveLogProb();
      }
      template <typename SubCategories>
      const char *getCategoryName(Classify<SubCategories>, MoveLogProb move)
      {
	const int diff = PieceEval::
	  computeDiffAfterMoveForRP(*env.state, move.getMove());
	return getNameInClassify(SubCategories(), move, diff);
      }
      template <typename T>
      const char *getCategoryName(T, MoveLogProb)
      {
	return T::getName();
      }
      template <typename Head, typename Tail>
      const char* getNameInClassify(CategoryList<Head,Tail>, MoveLogProb move,
				    int pieceValue)
      {
	const std::pair<bool,int> r = 
	  CategoryUtil<Head>::getProbIf(env, move.getMove(), pieceValue);
	if (r.first && (r.second == move.getLogProb()))
	  return Head::getName();
	return getNameInClassify(Tail(), move, pieceValue);
      }
      const char *getNameInClassify(NullCategory, MoveLogProb, int)
      {
	return "null?!";
      }
    };

  } // namespace category
} // namespace osl

template <typename Head, typename Tail>
osl::MoveLogProb osl::category::OrderOfMove::
generate(CategoryList<Head, Tail>)
{
  MoveLogProbVector moves;
  CategoryUtil<Head>::generate(env,moves);
  out.generated += moves.size();
  for (size_t i=0; i<moves.size(); ++i, ++(out.order))
  {
    if (moves[i].getMove() == target)
    {
      out.generatorOfEachMove(getCategoryName(Head(), moves[i]), moves[i]);
      return moves[i];
    }
    out.generatorOfEachMove(getCategoryName(Head(), moves[i]), moves[i]);
  }
  return generate(Tail());
}

#endif /* _ORDEROFMOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
