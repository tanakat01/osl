#include "osl/trace.h"
OSL_TRACE;

/* real_time.cc
 */
#include "osl/real_time.h"
#include <sstream>
std::string osl::RealTime::getEnd() const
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
