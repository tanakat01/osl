/* alarm.h
 */
#ifndef MISC_ALARM_H
#define MISC_ALARM_H

namespace osl
{
  namespace misc
  {
    /**
     * タイムアウトをつかまえるためのクラス.
     */
    class Alarm
    {
      static void catchSignal(int signum);
      static volatile int *notify;
    public:
      /**
       * @param timout タイムアウトが発生するまでの時間(秒)
       * @param notify 通知先 (時間が来たら1が書き込まれる)
       * @return 成功したか (既に設定されていたら失敗)
       */
      static bool set(int timeout, volatile int *notify);
      static void reset();
    };
  } // namespace misc
  using misc::Alarm;
} // namespace osl

#endif /* MISC_ALARM_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
