/* nearMask.cc
 */
#include "osl/nearMask.h"
#include <iostream>

std::ostream& osl::operator<<(std::ostream& os, NearMask m)
{
  return os << m.uintValue();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
