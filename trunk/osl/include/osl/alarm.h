/* alarm.h
 */
#ifndef _ALARM_H
#define _ALARM_H
#include <stdexcept>
#include <signal.h>
#include <unistd.h>
#include <cassert>

namespace osl
{
  struct AlarmException : std::runtime_error
  {
    AlarmException() : std::runtime_error("time out")
    {
    }
  };

  static void catchSignal(int signum)
  {
    assert(SIGALRM == signum);
    throw AlarmException();
  }

  /**
   * タイムアウトをつかまえるためのクラス.
   * @param timout タイムアウトが発生するまでの時間
   */
  class Alarm
  {
  public:
    Alarm(int timeout)
    {
      alarm(timeout);
      signal(SIGALRM, catchSignal);
    }
    
    ~Alarm()
    {
      alarm(0);
    }
  };
} // namespace osl

#endif /* _ALARM_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
