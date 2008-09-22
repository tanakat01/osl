/* ctime.cc
 */
#include "osl/misc/ctime.h"

const char *osl::ctime_r(const time_t *timep, char *buf)
{
  return ::ctime_r(timep, buf);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
