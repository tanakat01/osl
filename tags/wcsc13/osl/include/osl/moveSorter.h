/* moveSorter.h
 */
#ifndef _MOVESORTER_H
#define _MOVESORTER_H
#include "osl/evalTraits.h"
#include "osl/moveLogProb.h"
#include <map>

namespace osl
{
  /**
   * 大きい順に並べる比較
   */
  template <Player P> struct EvalCompareLarger
  {
    bool operator()(int l, int r) const
    {
      return betterThan<P>(l, r);
    }
  };
  /**
   * computeBestMoveLower で評価値(上限)が高い順に手を並べる使用
   * 本当は上から二つだけsort されていれば良いので over specification かもしれない
   */
  template<Player P>
  struct MtdfMoveSorter : public std::multimap<int,MoveLogProb,EvalCompareLarger<P> >
  {
  };
}


#endif /* _MOVESORTER_H */
