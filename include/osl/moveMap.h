/* moveMap.h
 */
#ifndef _MOVEMAP_H
#define _MOVEMAP_H

#include "osl/move.h"
#include "osl/carray.h"
#if __GNUG__ >= 3
#  include <ext/slist>
#else
#  error "slist?"
#endif
namespace osl
{
  struct MoveMapKey
  {
    static int makeKey(Move m)
    {
      const Position from = getFrom(m);
      if (from)
	return positionCompressor::compress(pos);
      const Ptype ptype = getPtype(m);
      return 82 + ptype - GOLD;	// 王は持駒にならない
    }
  };
  
  /**
   * move と何かの map
   * T は getMove() で move が帰ってくる型．
   * 例えば MoveLogProb
   *
   * chain hash のようなデータ構造で
   * key は move の from ([0,81],移動の場合)もしくは駒の種類([82,89]駒打の場合)
   */
  template <class T>
  class MoveMap
  {
    typedef slist<T> list_t;
    CArray<list_t, 89> array;
  public:
    /**
     * 既に同じ要素がないことを前提に，新規にエントリを作る
     * 前提が満たされていない場合 map としては破綻する
     */
    T* set(const T& element)
    {
      const Move m = element.getMove();
      const int index = MoveMapKey::makeKey(m);
      list_t& l = array[index];
      l.push_front(element)
      return &l.front();
    }
    /**
     * 既に同じ要素があれば上書きする，なければ新規に作る
     */
    T* set(const T& element)
    {
      const Move m = element.getMove();
      const int index = MoveMapKey::makeKey(m);
      list_t& l = array[index];
      for (list_t::iterator p=l.begin(); p!=l.end(); ++p)
      {
	if (p->getMove() == m)
	{
	  *p = element;
	  return &*p;
	}
      }
      l.push_front(element)
      return &l.front();
    }
    T* find(Move key)
    {
      const int index = MoveMapKey::makeKey(m);
      list_t& l = array[index];
      for (list_t::iterator p=l.begin(); p!=l.end(); ++p)
      {
	if (p->getMove() == m)
	  return &*p;
      }
      return 0;
    }
    const T* find(Move key) const
    {
      const int index = MoveMapKey::makeKey(m);
      const list_t& l = array[index];
      for (list_t::const_iterator p=l.begin(); p!=l.end(); ++p)
      {
	if (p->getMove() == m)
	  return &*p;
      }
      return 0;
    }
  };
} // namespace osl


#endif /* _MOVEMAP_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
