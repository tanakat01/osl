/* csa_time.cc
 */
#include "osl/csa_time.h"
#include <cstdio>

const std::string osl::CsaTime::
getStart() const
{
  std::string result(128,'\0');
  snprintf(&result[0], result.size(), "%ld", start.tv_sec);
  return result;
}

const std::string osl::
CsaTime::curruntTime()
{
  timeval current;
  gettimeofday(&current, 0);
  
  std::string result(128,'\0');
  snprintf(&result[0], result.size(), "%ld", current.tv_sec);
  return result;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
