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
    timeval end;

  public:
    /** 
     * @param timeval 残り時間(秒)
     */
    explicit RealTime (long timeleft, bool throwExceptionOnTimeout = false)
    {
      assert (false == throwExceptionOnTimeout);

      gettimeofday (&end, 0);
      end.tv_sec += timeleft;
    }

    explicit RealTime (timeval timeleft, bool throwExceptionOnTimeout = false)
    {
      assert (false == throwExceptionOnTimeout);

      gettimeofday (&end, 0);
      end.tv_sec += timeleft.tv_sec;
      end.tv_usec += timeleft.tv_usec;
    }


    bool
    timeLeft () const
    {
      timeval now;
      gettimeofday (&now , 0);

      if (now.tv_sec < end.tv_sec)
	{
	  return true;
	}
      else if (now.tv_sec == end.tv_sec)
	{
	  if (now.tv_usec < end.tv_usec)
	    {
	      return true;
	    }
	}
      return false;
    }

    timeval
    getTimeLeft () const
    {
      timeval now, ret;
      gettimeofday (&now , 0);

      ret.tv_sec = end.tv_sec - now.tv_sec;
      ret.tv_usec = end.tv_usec - now.tv_usec;

      if (ret.tv_usec < 0)
	{
	  --ret.tv_sec;
	  ret.tv_usec += 1000000;
	}

      return ret;
    }

    long getTimeLeftApprox () const
    {
      timeval now;

      gettimeofday (&now , 0);
      long ret = end.tv_sec - now.tv_sec;
      return ret;
    }

    const std::string getEnd() const;
  };
} // namespace misc
} // namespace osl


#endif //_REAL_TIME
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
