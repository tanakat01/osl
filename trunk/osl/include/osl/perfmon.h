#ifndef _PERFMON_H
#define _PERFMON_H
#include <iostream>
#include <string>
namespace osl{
static unsigned long long beg, end;
static inline void clock_start() {
  asm volatile(".byte 0x0f,0x31":"=A"(beg));
}
static inline void clock_stop(const char *message,int loop){
   asm volatile(".byte 0x0f,0x31":"=A"(end));
   asm volatile("emms");
   std::cout << message << " : take " << (end-beg) << "clocks, loop=" << loop 
             << ", clocks/loop=" <<  (double)(end - beg)/(double)(loop) 
             << std::endl;
}
}

#endif
