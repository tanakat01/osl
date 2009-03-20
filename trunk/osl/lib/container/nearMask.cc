/* nearMask.cc
 */
#include "osl/container/nearMask.h"
#include <iostream>

#ifndef MINIMAL
std::ostream& osl::container::operator<<(std::ostream& os, NearMask m)
{
  return os << m.uintValue();
}
#endif
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
