/* position8.cc
 */
#include "osl/container/position8.h"

#ifndef MINIMAL
std::ostream& osl::container::operator<<(std::ostream& os, const Position8& v)
{
  os << "Position8(";
  for (size_t i=0; i<v.size(); ++i)
    os << " " << v[i].x() << v[i].y();
  return os << ")";
}
#endif
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
