#ifndef _PERFMON_H
#define _PERFMON_H
#if defined(i386) || defined(__x86_64)
#define HAVE_TSC 1
#endif
#ifndef HAVE_TSC
#include <sys/resource.h>
#endif
#include <sys/time.h>
#include <iostream>
#include <cassert>
namespace osl
{
  struct PerfMon
  {
#ifdef HAVE_TSC
    static unsigned long long beg, end;
#else
    static rusage beg,end;
#endif
  };
  
  inline void clock_start() {
#ifdef HAVE_TSC
    unsigned int ax,dx;
    asm volatile("rdtsc\nmovl %%eax,%0\nmovl %%edx,%1":"=g"(ax),"=g"(dx): :"eax","edx");
    PerfMon::beg =
      (static_cast<unsigned long long>(dx)<<32)
      + static_cast<unsigned long long>(ax);
#else
    int ret=getrusage(RUSAGE_SELF, &PerfMon::beg);
    assert(ret==0);
#endif
  }
  inline unsigned long long clock_stop(){
#ifdef HAVE_TSC
    unsigned int ax,dx;
    asm volatile("rdtsc\nmovl %%eax,%0\nmovl %%edx,%1":"=g"(ax),"=g"(dx): :"eax","edx");
    PerfMon::end = (static_cast<unsigned long long>(dx)<<32)
      + static_cast<unsigned long long>(ax);
    return (PerfMon::end - PerfMon::beg);
#else
    int ret=getrusage(RUSAGE_SELF,&PerfMon::end);
    assert(ret==0);
    return (PerfMon::end.ru_utime.tv_sec - PerfMon::beg.ru_utime.tv_sec)*1000000
      +(PerfMon::end.ru_utime.tv_usec - PerfMon::beg.ru_utime.tv_usec);
#endif
  }

  void clock_message(unsigned long long cycles,
		     const char *message,int loop);
  inline void clock_stop(const char *message,int loop){
    const unsigned long long cycles=clock_stop();
    clock_message(cycles, message, loop);
  }

  class MeasureTimeLock
  {
    timeval start;
    std::ostream& os;
    char const* message;
  public:
    MeasureTimeLock (std::ostream& os, char const* message)
      : os (os), message (message)
    {
      assert (0 == gettimeofday(&start, NULL));
    }

    ~MeasureTimeLock ()
    {
      timeval end;
      assert (0 == gettimeofday(&end, NULL));

      end.tv_usec -= start.tv_usec;

      if (end.tv_usec < 0)
	{
	  end.tv_usec += 1000000;
	  --end.tv_sec;
	}
      end.tv_sec -= start.tv_sec;

      os << message << "\t"
	 << end.tv_sec << ":" << end.tv_usec
	 << std::endl;
    }
  };
}


#endif
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
