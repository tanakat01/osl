/* slist.h
 */
#ifndef SLIST_H
#define SLIST_H

#include "osl/stl/pool_allocator.h"
#include <boost/container/slist.hpp>

namespace osl
{
  namespace stl
  {
    /**
     * pool_allocator を使う slist のラッパ
     */
    template <class T, class Alloc=pool_allocator<T> >
    struct slist :
      boost::container::slist<T,Alloc>
    {
      slist() {}
      slist(const slist&);
      ~slist();

    };
    template <class T,class Alloc>
    slist<T,Alloc>::slist(const slist& src) :
      boost::container::slist<T,Alloc>(src)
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
