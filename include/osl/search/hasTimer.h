/* hasTimer.h
 */
#ifndef _HASTIMER_H
#define _HASTIMER_H
#include "osl/misc/realTime.h"
namespace osl
{
  namespace search
  {
    class HasTimer 
    {
      /** Ãµº÷½ªÎ»Í½Äê»þ¹ï */
      misc::RealTime stop_schedule;
    public:
      HasTimer() : stop_schedule(-1) {
      }
      virtual ~HasTimer();
      void setStopSchedule(const misc::RealTime& schedule) {
	stop_schedule = schedule;
      }
      bool hasSchedule() const {
	return ! stop_schedule.isInvalid();
      }
      const misc::RealTime stopSchedule() const {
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
