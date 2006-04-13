/* real_time.cc
 */
#include "osl/misc/realTime.h"
#include <sstream>
const std::string osl::misc::RealTime::getEnd() const
{
  Mutex::scoped_lock lk(mutex);
  std::ostringstream oss;
  oss << end.tv_sec;
  return oss.str();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
