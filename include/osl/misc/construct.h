/* construct.h
 */
#ifndef OSL_CONSTRUCT_H
#define OSL_CONSTRUCT_H

#include <boost/type_traits/has_trivial_destructor.hpp>
#include <iterator>
#include <memory>
#include <cassert>
namespace osl
{
  namespace misc
  {
    template <typename T1, typename T2>
    void construct(T1* ptr, const T2& value)
#ifdef __GNUC__
      __attribute__((nonnull (1)))
#endif
      ;
    
    template <typename T1, typename T2>
    inline
    void construct(T1* ptr, const T2& value)
    {
      assert(ptr);
      ::new(ptr) T1(value);
    }

    template <typename T>
    inline void destroy(T *ptr) 
    {
      ptr->~T(); 
    }

    template <typename ForwardIterator>
    inline void destroy(ForwardIterator first, ForwardIterator last)
    {
      typedef typename std::iterator_traits<ForwardIterator>::value_type
	value_type;
      if (boost::has_trivial_destructor<value_type>::value)
	return;
      for (; first != last; ++first)
	destroy(&*first);
    }
  }
}


#endif /* OSL_CONSTRUCT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
