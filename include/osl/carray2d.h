/* carray2d.h
 */
#ifndef _CARRAY2D_H
#define _CARRAY2D_H
#include <cstddef>
#include <cassert>

namespace osl
{
  template <typename Array, typename T>
  struct CArray2dProxy
  {
    typedef Array array_t;
    // ここを T* にしても遅い
    array_t& a;
    size_t i;
    CArray2dProxy(array_t *ia, size_t ii) : a(*ia), i(ii)
    {
    }
    T& operator[](size_t j) const
    {
      return a(i,j);
    }
  };

  /**
   * CArray の2次元版
   *
   * 1次元 と違ってなかなか速いものを作れない
   */
  template <typename T, size_t Capacity1, size_t Capacity2>
  class CArray2d
  {
    T elements[Capacity1][Capacity2];
  public:
    typedef CArray2d<T,Capacity1,Capacity2> array_t;
    typedef CArray2dProxy<array_t,T> proxy_t;
    typedef CArray2dProxy<const array_t, const T> const_proxy_t;
    
    const proxy_t operator[] (size_t i) 
    {
      assert(i < Capacity1);
      return proxy_t(this,i);
    }
    T& operator()(size_t i, size_t j)
    {
      assert(i < Capacity1);
      assert(j < Capacity2);
      return elements[i][j];
    }
    
    const const_proxy_t operator[] (size_t i) const
    {
      assert(i < Capacity1);
      return const_proxy_t(this,i);
    }
    const T& operator()(size_t i, size_t j) const
    {
      assert(i < Capacity1);
      assert(j < Capacity2);
      return elements[i][j];
    }

    size_t capacity1() const { return Capacity1; }
    size_t capacity2() const { return Capacity2; }
  };
}


#endif /* _FIXED_CAPACITY_VECTOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
