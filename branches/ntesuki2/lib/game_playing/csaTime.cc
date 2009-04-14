/* csa_time.cc
 */
#include "osl/game_playing/csaTime.h"
#include <cstdio>

const std::string osl::game_playing::CsaTime::
getStart() const
{
  std::string result(128,'\0');
  int sec = start.tv_sec;
  snprintf(&result[0], result.size(), "%d", sec);
  return result;
}

const std::string osl::
game_playing::CsaTime::curruntTime()
{
  timeval current;
  gettimeofday(&current, 0);
  
  std::string result(128,'\0');
  int sec = current.tv_sec;
  snprintf(&result[0], result.size(), "%d", sec);
  return result;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
