/* alarm.h
 */
#ifndef MISC_ALARM_H
#define MISC_ALARM_H
#include <stdexcept>
#include <signal.h>
#include <unistd.h>
#include <cassert>

namespace osl
{
  namespace misc
  {
    struct AlarmException : std::runtime_error
    {
      AlarmException() : std::runtime_error("time out")
      {
      }
    };
    /**
     * タイムアウトをつかまえるためのクラス.
     * @param timout タイムアウトが発生するまでの時間
     */
    class Alarm
    {
    public:
      static void catchSignal(int signum);
#if 0
      /**
       * - .cc ファイルで定義すべき
       * - signal handler 内でthrow して良いか 検証が必要
       */
      static void catchSignal(int signum)
      {
	assert(SIGALRM == signum);
	throw AlarmException();
      }
#endif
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
  } // namespace misc
} // namespace osl

#endif /* MISC_ALARM_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
