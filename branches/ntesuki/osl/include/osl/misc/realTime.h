#ifndef _REAL_TIME_H
#define _REAL_TIME_H

#include <string>
#include <sys/time.h>
#include <stdexcept>
#include <cassert>

namespace osl
{
namespace misc
{
  struct NoMoreTime : std::runtime_error
  {
    NoMoreTime() : std::runtime_error("time limit over")
    {
    }
  };

  class RealTime
  {
    timeval start, end;
  public:
    /** 
     * @param timeval 残り時間(秒)
     */
    explicit RealTime (long timeleft)
    {
      gettimeofday (&start, 0);
      end = start;
      end.tv_sec += timeleft;
    }

    explicit RealTime (timeval timeleft)
    {
      gettimeofday (&start, 0);
      end = start;
      end.tv_sec += timeleft.tv_sec;
      end.tv_usec += timeleft.tv_usec;
    }

    bool isInvalid() const {
      return end.tv_sec - start.tv_sec < 0;
    }

    bool
    timeLeft () const
    {
      return getTimeLeftInSeconds() > 0;
    }

    timeval getTimeLeft () const
    {
      timeval now;
      gettimeofday (&now , 0);
      return diff(end, now);
    }
    int getTimeLeftInSeconds () const
    {
      return getTimeLeft().tv_sec;
    }
    double getTimeLeftInDouble () const
    {
      return toDouble(getTimeLeft());
    }
    timeval getConsumed () const
    {
      timeval now;
      gettimeofday (&now , 0);
      return diff(now, start);
    }
    double getConsumedInDouble() const
    {
      return toDouble(getConsumed());
    }

    const std::string getEnd() const;

    static timeval diff(timeval l, timeval r)
    {
      timeval ret;
      ret.tv_sec = l.tv_sec - r.tv_sec;
      ret.tv_usec = l.tv_usec - r.tv_usec;

      if (ret.tv_usec < 0)
	{
	  --ret.tv_sec;
	  ret.tv_usec += 1000000;
	}

      return ret;
    }
    static double toDouble(timeval t) {
      return t.tv_sec + t.tv_usec/1000000.0;
    }
  };
} // namespace misc
} // namespace osl


#endif //_REAL_TIME
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
