/* moveMap.h
 */
#ifndef _MOVEMAP_H
#define _MOVEMAP_H

#include "osl/move.h"
#include "osl/carray.h"
#include "osl/positionCompressor.h"
#if 0
#  if __GNUG__ >= 3
#    include <ext/slist>
#  else
#    error "do you have slist?"
#  endif
#endif
#include <vector>
#include <algorithm>
#include <cassert>

namespace osl
{
  template <class T>
  class MoveMap : private std::vector<T>
  {
  public:
    typedef std::vector<T> base_t;
    using base_t::swap;
    using base_t::clear;
    using base_t::begin;
    using base_t::end;
    using base_t::const_iterator;

    /**
     * 既に同じ要素がないことを前提に，新規にエントリを作る
     * 前提が満たされていない場合 map としては破綻する
     */
    T* insertNoCheck(const T& element)
    {
      push_back(element);
      return &back();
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
  
  struct MoveMapKey
  {
    static size_t makeKey(Move m)
    {
      assert(m);
      const Position from = getFrom(m);
      if (from)
	return PositionCompressor::compress(from) - 1;
      // drop
      return PositionCompressor::compress(getTo(m)) - 1;
    }
  };

  // この辺 CVS Repository が復活したら整理
#if 0
  template <class T>
  struct DefaultConstruction
  {
    T operator()() const
    {
      return T();
    }
  };
  
  /**
   * move と何かの map
   * T は getMove() で move が帰ってくる型．
   * 例えば MoveLogProb
   *
   * pair<Move,X> の様にしなかったのは，X の中にMove を中に置いたほう
   * が object layout で得をする事があるかもしれないという判断。
   *
   * chain hash のようなデータ構造で
   * key は [0,80] で move の from (移動の場合)もしくは to (駒打の場合)
   * (1,1) を 0, (9,9) を 80 に対応させる
   *
   * MOVE_INVALID を sentinel にしているので要素としては使用不可。
   */
  template <class T, class SentinelMaker = DefaultConstruction<T> >
  class MoveMap
  {
  public:
    typedef __gnu_cxx::slist<T> list_t;
    static const size_t MaxIndex = 81;
  private:
    typedef CArray<list_t, MaxIndex+1> array_t;	// 最後は番兵
    array_t array;
  public:
    MoveMap()
    {
      const T sentinel = SentinelMaker()();
      assert(sentinel.getMove() == MOVE_INVALID);
      array[MaxIndex].push_front(sentinel);
    }
    void swap(MoveMap& r)
    {
      for (size_t i=0; i<MaxIndex; ++i)
	array[i].swap(r.array[i]);
    }
    void clear()
    {
      for (size_t i=0; i<MaxIndex; ++i)
	array[i].clear();
    }

    /**
     * 既に同じ要素がないことを前提に，新規にエントリを作る
     * 前提が満たされていない場合 map としては破綻する
     */
    T* insertNoCheck(const T& element)
    {
      const Move m = element.getMove();
      const int index = MoveMapKey::makeKey(m);
      list_t& l = array[index];
      l.push_front(element);
      return &l.front();
    }
    /**
     * 既に同じ要素があれば上書きする，なければ新規に作る
     */
    T* assign(const T& element)
    {
      const Move m = element.getMove();
      const int index = MoveMapKey::makeKey(m);
      list_t& l = array[index];
      for (typename list_t::iterator p=l.begin(); p!=l.end(); ++p)
      {
	if (p->getMove() == m)
	{
	  *p = element;
	  return &*p;
	}
      }
      l.push_front(element);
      return &l.front();
    }
    T* find(Move key);
    const T* find(Move key) const
    {
      const int index = MoveMapKey::makeKey(m);
      const list_t& l = array[index];
      for (typename list_t::const_iterator p=l.begin(); p!=l.end(); ++p)
      {
	if (p->getMove() == m)
	  return &*p;
      }
      return 0;
    }

    class iterator;
    friend class iterator;
    struct iterator
    {
      typedef list_t* array_iter_t;
      typedef typename list_t::iterator list_iter_t;
      array_iter_t cur_list;
      list_iter_t list_iter;

      void advance()
      {
	while (list_iter == cur_list->end())
	{
	  ++cur_list;
	  list_iter = cur_list->begin();
	}
	if (list_iter->getMove() == MOVE_INVALID)
	  list_iter = cur_list->end();
      }

      explicit iterator(array_iter_t a)	// begin 用
	: cur_list(a), list_iter(a->begin())
      {
	advance();
      }
      explicit iterator(list_iter_t l)	// end 用
	: cur_list(0), list_iter(l)
      {
      }

      T& operator*() { return *list_iter; }
      T* operator->() { return &*list_iter; }
      iterator& operator++()
      {
	++list_iter;
	advance();
	return *this;
      }
      bool operator==(const iterator& r)
      {
	return list_iter == r.list_iter;
      }
      bool operator!=(const iterator& r)
      {
	return ! (operator==(r));
      }
    };				// iterator
    iterator begin()
    {
      return iterator(array.begin());
    }
    iterator end()
    {
      return iterator((array.begin()+MaxIndex)->end());
    }
  };
  template <class T, class SentinelMaker>
  T* MoveMap<T,SentinelMaker>::find(Move key)
  {
    const int index = MoveMapKey::makeKey(key);
    list_t& l = array[index];
    for (typename list_t::iterator p=l.begin(); p!=l.end(); ++p)
    {
      if (p->getMove() == key)
	return &*p;
    }
    return 0;
  }
#endif
} // namespace osl


#endif /* _MOVEMAP_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
