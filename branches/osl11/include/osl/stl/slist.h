/* slist.h
 */
#ifndef SLIST_H
#define SLIST_H

#include "osl/stl/pool_allocator.h"
#include <boost/version.hpp>
#if BOOST_VERSION >= 105500
#  include <boost/container/slist.hpp>
#else
#  include <ext/slist>
#endif


namespace osl
{
  namespace stl
  {
    /**
     * pool_allocator を使う slist のラッパ
     */
    template <class T, class Alloc=pool_allocator<T> >
    struct slist :
#if BOOST_VERSION >= 105500
      boost::container::slist<T,Alloc>
#else
      __gnu_cxx::slist<T,Alloc>
#endif
    {
      slist() {}
      slist(const slist&);
      ~slist();

    };
    template <class T,class Alloc>
    slist<T,Alloc>::slist(const slist& src) :
#if BOOST_VERSION >= 105500
      boost::container::slist<T,Alloc>(src)
#else
      __gnu_cxx::slist<T,Alloc>(src)
#endif
    {
    }
    template <class T,class Alloc>
    slist<T,Alloc>::~slist()
    {
    }
  } // namespace stl
  using stl::slist;
} // namespace stl


#endif /* SLIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
