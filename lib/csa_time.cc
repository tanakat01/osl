/* csa_time.cc
 */
#include "osl/csa_time.h"
#include <cstdio>

osl::string osl::CsaTime::
getStart() const
{
  string result(128,'\0');
  snprintf(&result[0], result.size(), "%ld", start.tv_sec);
  return result;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
