/* moveSorter.h
 */
#ifndef _MOVESORTER_H
#define _MOVESORTER_H
#include "osl/evalCompareLarger.h"
#include "osl/moveLogProb.h"
#include "osl/stl/multimap.h"

namespace osl
{
  /**
   * computeBestMoveLower で評価値(上限)が高い順に手を並べる使用
   * 本当は上から二つだけsort されていれば良いので over specification かもしれない
   */
  template<Player P>
  struct MtdfMoveSorter : private multimap<int,MoveLogProb,EvalCompareLarger<P> >
  {
    typedef multimap<int,MoveLogProb,EvalCompareLarger<P> > base_t;
    using base_t::iterator;
    using base_t::const_iterator;
    using base_t::size;
    using base_t::empty;
    using base_t::begin;
    using base_t::end;

    // 重いメンバはあらかじめコンパイルする
    MtdfMoveSorter();
    ~MtdfMoveSorter();
    
    void insert(const std::pair<int,MoveLogProb>&);
    void insert(typename base_t::iterator hint, const std::pair<int,MoveLogProb>&);
    void erase(typename base_t::iterator first, typename base_t::iterator last);
    void clear();
    void swap(MtdfMoveSorter& o);
    /**
     * @param showElements 表示する要素の数 0 なら全部
     */
    void dump(size_t showElements=0) const;
  };
}


#endif /* _MOVESORTER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
