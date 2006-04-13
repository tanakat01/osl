/* hasTimer.h
 */
#ifndef _HASTIMER_H
#define _HASTIMER_H
#include "osl/misc/realTime.h"
#include "osl/misc/lightMutex.h"
namespace osl
{
  namespace search
  {
    class HasTimer 
    {
      /** Ãµº÷½ªÎ»Í½Äê»þ¹ï */
      misc::RealTime stop_schedule;
      typedef LightMutex Mutex;
      mutable Mutex mutex;
    public:
      HasTimer() : stop_schedule(-1) {
      }
      HasTimer(const HasTimer& src) : stop_schedule(src.stopSchedule()) {
      }
      virtual ~HasTimer();
      void setStopSchedule(const misc::RealTime& schedule) {
	Mutex::scoped_lock lk(mutex);
	stop_schedule = schedule;
      }
      bool hasSchedule() const {
	Mutex::scoped_lock lk(mutex);
	return ! stop_schedule.isInvalid();
      }
      const misc::RealTime stopSchedule() const {
	Mutex::scoped_lock lk(mutex);
	return stop_schedule;
      }
    };
  } // namespace search
} // namespace osl


#endif /* _HASTIMER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
