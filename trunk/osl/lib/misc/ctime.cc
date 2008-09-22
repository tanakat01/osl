/* ctime.cc
 */
#include "osl/misc/ctime.h"

const char *osl::ctime_r(const time_t *timep, char *buf)
{
#ifdef __MINGW32__
  return "Not Implemented Yet: ctime_r";
#else
  return ::ctime_r(timep, buf);
#endif
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
