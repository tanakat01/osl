#ifndef _PERFMON_H
#define _PERFMON_H
#include <iostream>
#include <iomanip>
#if defined(i386) || defined(__x86_64)
#define HAVE_TSC 1
#endif
#ifndef HAVE_TSC
#include <sys/time.h>
#include <sys/resource.h>
#endif
namespace osl{
#ifdef HAVE_TSC
  static unsigned long long beg, end;
#else
  static rusage beg,end;
#endif

  static inline void clock_start() {
#ifdef HAVE_TSC
    unsigned int ax,dx;
    asm volatile("rdtsc\nmovl %%eax,%0\nmovl %%edx,%1":"=g"(ax),"=g"(dx)::"eax","edx");
    beg= (static_cast<unsigned long long>(dx)<<32)+static_cast<unsigned long long>(ax);
#else
    int ret=getrusage(RUSAGE_SELF,&beg);
    assert(ret==0);
#endif
  }
  static inline unsigned long long clock_stop(){
#ifdef HAVE_TSC
    unsigned int ax,dx;
    asm volatile("rdtsc\nmovl %%eax,%0\nmovl %%edx,%1":"=g"(ax),"=g"(dx)::"eax","edx");
    end= (static_cast<unsigned long long>(dx)<<32)+static_cast<unsigned long long>(ax);
    return (end-beg);
#else
    int ret=getrusage(RUSAGE_SELF,&end);
    assert(ret==0);
    return (end.ru_utime.tv_sec-beg.ru_utime.tv_sec)*1000000+
      (end.ru_utime.tv_usec-beg.ru_utime.tv_usec);
#endif
  }

  static inline void clock_message(unsigned long long cycles,
				   const char *message,int loop){
#ifdef HAVE_TSC
    std::cerr << std::dec << message << " : take " << cycles << 
      " clocks, loop= " << loop 
	      << " clocks/loop= " <<  (cycles/loop) << "." 
	      << std::setfill('0') << std::setw(2) 
	      << (cycles*100/loop)-(cycles/loop)*100 
	      << std::endl;
#else
    std::cerr << std::dec << message << " : take " << cycles << 
      " microSecs, loop= " << loop 
	      << " microSecs/loop= " <<  (cycles/loop) << "." 
	      << std::setfill('0') << std::setw(2) 
	      << (cycles*100/loop)-(cycles/loop)*100 
	      << std::endl;
#endif
  }

  static inline void clock_stop(const char *message,int loop){
    const unsigned long long cycles=clock_stop();
    clock_message(cycles, message, loop);
  }
}

#endif
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
