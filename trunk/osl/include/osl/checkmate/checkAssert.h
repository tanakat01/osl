/* checkAssert.h
 */
#ifndef _CHECKASSERT_H
#define _CHECKASSERT_H
#include <cassert>

namespace osl
{
  namespace checkmate
  {
    void checkAbort();
  } // namespace checkmate
} // namespace osl

#define check_assert(x) assert((x) || (checkAbort(),0))

#endif /* _CHECKASSERT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
