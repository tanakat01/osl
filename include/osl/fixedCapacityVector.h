/* fixedCapacityVector.h
 */
#ifndef _FIXED_CAPACITY_VECTOR_H
#define _FIXED_CAPACITY_VECTOR_H
#include <algorithm>
#include <cstddef>
#include <cassert>
namespace osl
{
  template <typename T, size_t Capacity>
  class FixedCapacityVector
  {
    T elements[Capacity];
    size_t index;
  public:
    FixedCapacityVector() : index(0) {}

    void add(const T& e)
    {
      elements[index++] = e;
      assert(size()<Capacity);
    }
    void clear()
    {
      index = 0;
    }

    typedef T* iterator;
    iterator begin() { return &elements[0]; }
    iterator end() { return &elements[index]; }

    /** 重複する要素を取り除く */
    void unique()
    {
      std::sort(begin(),end());
      iterator last = std::unique(begin(), end());
      index = (last - begin());
    }

    size_t size() const { return index; }
    size_t capacity() const { return Capacity; }
    
    T const& operator[] (size_t i) const{
      assert(i < Capacity);
      return elements[i];
    }
    /**
     * この操作をおこなうとuniqueではなくなる
     */
    void replace(size_t i,T const& element){
      assert(i < Capacity);
      elements[i]=element;
    }

    typedef const T* const_iterator;
    const_iterator begin() const { return &elements[0]; }
    const_iterator end()   const { return &elements[index]; }

    bool isMember(const T& e, const_iterator first, const_iterator last) const
    {
      return std::find(first, last, e) != last;
    }
    bool isMember(const T& e) const
    {
      return isMember(e, begin(), end());
    }
  };
}


#endif /* _FIXED_CAPACITY_VECTOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
