/* pointerSet.h
 */
#ifndef _POINTERSET_H
#define _POINTERSET_H

#include <ext/hash_set>

namespace __gnu_cxx
{
  template <class T> struct hash;
  template <class T> struct hash<T*>
  {
    size_t operator()(const T *pointer) const
    {
      return reinterpret_cast<size_t>(pointer)/8;
    }
  };
}

namespace osl
{
  template <class T>
  struct PointerSet : public __gnu_cxx::hash_set<const T*>
  {
  };
} // namespace osl

#endif /* _POINTERSET_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
