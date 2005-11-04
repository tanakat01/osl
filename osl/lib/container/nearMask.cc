/* nearMask.cc
 */
#include "osl/container/nearMask.h"
#include <iostream>

std::ostream& osl::container::operator<<(std::ostream& os, NearMask m)
{
  return os << m.uintValue();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
