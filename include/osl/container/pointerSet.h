/* pointerSet.h
 */
#ifndef _POINTERSET_H
#define _POINTERSET_H

#include "osl/stl/hash_set.h"
#include "osl/stl/pointerHash.h"

namespace osl
{
  namespace container
  {
    template <class T>
    struct PointerSet : public stl::hash_set<const T*, osl::stl::hash<T*> >
    {
    };
  } // namespace container
} // namespace osl

#endif /* _POINTERSET_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
