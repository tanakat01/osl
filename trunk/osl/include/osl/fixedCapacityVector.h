/* fixedCapacityVector.h
 */
#ifndef _FIXEDCAPACITYVECTOR_H
#define _FIXEDCAPACITYVECTOR_H
#include <algorithm>
#include <cstddef>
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
      assert(size()<MoveMax);
    }
    void clear()
    {
      index = 0;
    }

    /** 重複する要素を取り除く */
    void uniquify()
    {
      const iterator first = begin();
      iterator read = first;
      iterator write = first;
      while (read != end())
      {
	if (! isMember(*read, first, write))
	{
	  *write++ = *read;
	}
	++read;
      }
      index = (write - first);
    }

    typedef T* iterator;
    iterator begin() { return &elements[0]; }
    iterator end() { return &elements[index]; }

    size_t size() const { return index; }
    size_t capacity() const { return Capacity; }
    
    T const& operator[] (size_t i) const{
      assert(i < Capacity);
      return elements[i];
    }

    typedef const T* const_iterator;
    const_iterator begin() const { return &elements[0]; }
    const_iterator end()   const { return &elements[index]; }

    bool isMember(const T& e, const_iterator first, const_iterator last)
    {
      return std::find(first, last, e) != last;
    }
    bool isMember(const T& e)
    {
      return isMember(e, begin(), end());
    }
  };
}


#endif /* _FIXEDCAPACITYVECTOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
