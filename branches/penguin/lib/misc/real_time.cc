/* real_time.cc
 */
#include "osl/misc/real_time.h"
#include <sstream>
const std::string osl::misc::RealTime::getEnd() const
{
  std::ostringstream oss;
  oss << end.tv_sec;
  return oss.str();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
