/* pointerSet.h
 */
#ifndef _POINTERSET_H
#define _POINTERSET_H

#include "osl/stl/hash_set.h"
#include "osl/pointerHash.h"

namespace osl
{
  template <class T>
  struct PointerSet : public stl::hash_set<const T*>
  {
  };
} // namespace osl

#endif /* _POINTERSET_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
