/* alarm.h
 */
#ifndef MISC_ALARM_H
#define MISC_ALARM_H

#ifdef __MINGW32__
#define	SIGALRM		14	/* Alarm clock (POSIX).  */
#endif

namespace osl
{
  namespace misc
  {
    struct AlarmSwitch
    {
      volatile int *notify;
      explicit AlarmSwitch(volatile int *notify) : notify(notify)
      {
      }
    };
    
    /**
     * タイムアウトをつかまえるためのクラス.
     */
    class Alarm
    {
      static void catchSignal(int signum);
      // 値は書換わる, ポインタも書換わりうる
      static volatile int * volatile notify;
    public:
      enum { 
	/** 監視中 */
	WATCHING, 
	/** タイムアウトした */
	TIMEOUT, 
	/** alarm利用不可 */
	UNAVAILABLE 
      };
      /**
       * @param timout タイムアウトが発生するまでの時間(秒)
       * @param notify 通知先 (時間が来たらTIMEOUTが書き込まれる)
       * @return 成功したか (既に設定されていたら失敗)
       */
      static bool set(int timeout, AlarmSwitch alarm);
      static void reset(AlarmSwitch alarm);
    };
  } // namespace misc
  using misc::Alarm;
  using misc::AlarmSwitch;
} // namespace osl

#endif /* MISC_ALARM_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
