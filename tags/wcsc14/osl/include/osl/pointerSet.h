/* pointerSet.h
 */
#ifndef _POINTERSET_H
#define _POINTERSET_H

#include "osl/stl/hash_set.h"

namespace osl
{
  template <class T> struct hash<T*>
  {
    size_t operator()(const T *pointer) const
    {
      return reinterpret_cast<size_t>(pointer)/8;
    }
  };
  template <class T>
  struct PointerSet : public hash_set<const T*>
  {
  };
} // namespace osl

#endif /* _POINTERSET_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
