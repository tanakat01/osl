/* real_time.cc
 */
#include "osl/real_time.h"
#include <sstream>
osl::string osl::RealTime::getEnd() const
{
  std::ostringstream oss;
  oss << end.tv_sec;
  std::string result = oss.str();
  return osl::string(result.c_str());
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
