#ifndef _PERFMON_H
#define _PERFMON_H
#include <iostream>
#include <string>
#include <iomanip>
namespace osl{
static unsigned long long beg, end;
static inline void clock_start() {
  asm volatile(".byte 0x0f,0x31":"=A"(beg));
}
static inline void clock_stop(const char *message,int loop){
   asm volatile(".byte 0x0f,0x31":"=A"(end));
   //   asm volatile("emms");
   int cycles=static_cast<int>(end-beg);
   std::cout << std::dec << message << " : take " << cycles << "clocks, loop=" << loop 
             << ", clocks/loop=" <<  (cycles/loop) << "." 
	     << std::setfill('0') << std::setw(2) 
	     << (cycles*100/loop)-(cycles/loop)*100 
             << std::endl;
}
}

#endif
