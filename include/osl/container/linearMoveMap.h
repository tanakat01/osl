/* linearMoveMap.h
 */
#ifndef CONTAINER_LINEARMOVEMAP_H
#define CONTAINER_LINEARMOVEMAP_H

#include "osl/misc/carray.h"
#include "osl/stl/vector.h"
#include "osl/move.h"
#include <algorithm>
#include <cassert>

namespace osl
{
  namespace container
  {
  /**
   * Move と T のmap をvectorに詰めたもの．
   */
  template <class T>
  class LinearMoveMap : private vector<T>
  {
  public:
    typedef vector<T> base_t;
    using base_t::swap;
    using base_t::clear;
    using base_t::begin;
    using base_t::end;
    using base_t::const_iterator;
    using base_t::iterator;
    using base_t::size;
    using base_t::empty;

    /**
     * 既に同じ要素がないことを前提に，新規にエントリを作る
     * 前提が満たされていない場合 map としては破綻する
     */
    T* insertNoCheck(const T& element)
    {
      push_back(element);
      return &base_t::back();
    }
    /**
     * 既に同じ要素があれば上書きする，なければ新規に作る
     */
    T* assign(const T& element)
    {
      const Move m = element.getMove();
      T *p = find(m);
      if (p)
      {
	*p = element;
	return p;
      }
      return insertNoCheck(element);
    }
    T* find(Move key)
    {
      for (typename base_t::iterator p=begin(); p!=end(); ++p)
      {
	if (p->getMove() == key)
	  return &*p;
      }
      return 0;
    }
    const T* find(Move key) const
    {
      for (typename base_t::const_iterator p=begin(); p!=end(); ++p)
      {
	if (p->getMove() == key)
	  return &*p;
      }
      return 0;
    }
  };
} // namespace container
  using container::LinearMoveMap;
} // namespace osl


#endif /* _MOVEMAP_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
