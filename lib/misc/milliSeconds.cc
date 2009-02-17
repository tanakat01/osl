/* real_time.cc
 */
#include "osl/misc/milliSeconds.h"

const osl::misc::MilliSeconds osl::misc::MilliSeconds::elapsed()
{
  timeval now;
  gettimeofday(&now, 0);
  return MilliSeconds((int64_t)now.tv_sec*1000 + now.tv_usec/1000);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
