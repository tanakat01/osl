/* slist.h
 */
#ifndef SLIST_H
#define SLIST_H

#include "osl/stl/pool_allocator.h"
#include <ext/slist>

namespace osl
{
  /**
   * pool_allocator を使うためのラッパ
   */
  template <class T>
  struct slist : __gnu_cxx::slist<T,pool_allocator<T> >
  {
  };
}

#endif /* SLIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
