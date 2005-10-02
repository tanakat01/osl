#ifndef _CSA_TIME_H
#define _CSA_TIME_H
#include <string>
#include <sys/time.h>

namespace osl
{
  namespace game_playing
  {
  class CsaTime
  {
    timeval start, opmove, mymove;
    long mytimeleft, optimeleft;
  public:
    explicit CsaTime(long timeleft) 
      : mytimeleft(timeleft), optimeleft(timeleft)
    {
      gettimeofday(&start, 0);
      mymove=opmove=start;
    }
    CsaTime(long myTimeLeft, long opTimeLeft) 
      : mytimeleft(myTimeLeft), optimeleft(opTimeLeft)
    {
      gettimeofday(&start, 0);
      mymove=opmove=start;
    }
    long makeOpMove() {
      gettimeofday(&opmove, 0);
      long ret = opmove.tv_sec - mymove.tv_sec;
      if (opmove.tv_usec < mymove.tv_usec) { ret--; }
      if (ret == 0) { ret = 1; }
      optimeleft -= ret;
      return ret;
    }
    long makeMyMove() {
      gettimeofday(&mymove, 0);
      long ret = mymove.tv_sec - opmove.tv_sec;
      if(mymove.tv_usec < opmove.tv_usec) { ret--; }
      if(ret == 0) { ret = 1; }
      mytimeleft -= ret;
      return ret;
    }
    long getMyLeft() const { return mytimeleft; }
    long getOpLeft() const { return optimeleft; }
    const std::string getStart() const;
    static const std::string curruntTime();
  };
} // namespace game_playing
} // namespace osl
#endif //_CSA_TIME
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
