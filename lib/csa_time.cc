#include "osl/trace.h"
OSL_TRACE;

/* csa_time.cc
 */
#include "osl/csa_time.h"
#include <cstdio>

std::string osl::CsaTime::
getStart() const
{
  std::string result(128,'\0');
  snprintf(&result[0], result.size(), "%ld", start.tv_sec);
  return result;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
