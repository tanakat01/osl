/* orderOfMove.h
 */
#ifndef _ORDEROFMOVE_H
#define _ORDEROFMOVE_H

#include "osl/category/categoryEnv.h"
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
      int *order;
      int *generated;
      const char *& name;
    public:
      OrderOfMove(const CategoryEnv& e, Move t, int *o, int *g, const char *& n)
	: env(e), target(t), order(o), generated(g), name(n)
      {
	*order = 0;
      }
      template <typename Head, typename Tail>
      MoveLogProb generate(CategoryList<Head, Tail>)
      {
	MoveLogProbVector moves;
	CategoryUtil<Head>::generate(env,moves);
	*generated += moves.size();
	for (size_t i=0; i<moves.size(); ++i, ++(*order))
	{
	  if (moves[i].getMove() == target)
	  {
	    name = Head::getName();
	    return moves[i];
	  }
	}
	return generate(Tail());
      }
      MoveLogProb generate(NullCategory)
      {
	return MoveLogProb();
      }
    };

  } // namespace category
} // namespace osl

#endif /* _ORDEROFMOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
