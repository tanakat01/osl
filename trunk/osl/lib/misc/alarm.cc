/* alarm.cc
 */
#include "osl/misc/alarm.h"
#include <signal.h>
#include <unistd.h>
#include <cassert>

volatile int *osl::misc::Alarm::notify = 0;

void osl::misc::
Alarm::catchSignal(int signum)
{
  assert(SIGALRM == signum);
  if (notify)
    *notify = 1;
  notify = 0;
}

bool osl::misc::
Alarm::set(int timeout, volatile int *notify)
{
  assert(notify);
  if (Alarm::notify)
    return false;
  Alarm::notify = notify;
  signal(SIGALRM, catchSignal);
  alarm(timeout);
  return true;
}

void osl::misc::
Alarm::reset()
{
  notify = 0;
  alarm(0);
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
