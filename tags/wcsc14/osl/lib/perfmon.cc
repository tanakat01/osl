/* perfmon.cc
 */
#include "osl/perfmon.h"
#include <iostream>
#include <iomanip>

#ifdef HAVE_TSC
unsigned long long osl::PerfMon::beg, osl::PerfMon::end;
#else
rusage osl::PerfMon::beg, osl::PerfMon::end;
#endif

void osl::clock_message(unsigned long long cycles,
			const char *message,int loop)
{
#ifdef HAVE_TSC
  const char *unit = "clocks";
#else
  const char *unit = "microSecs";
#endif  
  std::cerr << std::dec << message << " : take " << cycles 
	    << " " << unit << ", loop= " << loop;
  if (loop)
    std::cerr << " clocks/loop= " <<  (cycles/loop) << "." 
	      << std::setfill('0') << std::setw(2) 
	      << (cycles*100/loop)-(cycles/loop)*100;
  std::cerr << std::endl;
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
