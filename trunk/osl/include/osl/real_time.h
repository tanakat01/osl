#ifndef _REAL_TIME_H
#define _REAL_TIME_H
#include <sys/time.h>
#include <sstream>
#include <cassert>
#include <boost/static_assert.hpp>

namespace osl
{

  class RealTime
  {
    timeval end;

  public:
    RealTime (long timeleft, bool throwExceptionOnTimeout = false)
    {
      assert (false == throwExceptionOnTimeout);

      gettimeofday (&end, 0);
      end.tv_sec += timeleft;
    }

    RealTime (timeval timeleft, bool throwExceptionOnTimeout = false)
    {
      assert (false == throwExceptionOnTimeout);

      gettimeofday (&end, 0);
      end.tv_sec += timeleft.tv_sec;
      end.tv_usec += timeleft.tv_usec;
    }


    bool
    timeLeft ()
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
    getTimeLeft ()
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

    long getTimeLeftApprox ()
    {
      timeval now;

      gettimeofday (&now , 0);
      long ret = end.tv_sec - now.tv_sec;
      return ret;
    }

    std::string getEnd()
    {
      std::ostringstream oss;
      oss << end.tv_sec;
      return oss.str();
    }
  };
}


#endif //_REAL_TIME
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
