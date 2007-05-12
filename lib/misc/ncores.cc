#include "osl/misc/ncores.h"
#include <assert.h>

#if defined(__linux)
#   include <unistd.h>
#elif defined(__APPLE__)
#   include <mach/mach.h>
#   include <mach/machine.h>
#endif

int osl::misc::
ncores() {
  int cpuCount = 1;

#if defined(__linux)
  cpuCount = sysconf(_SC_NPROCESSORS_ONLN);
#elif defined(__APPLE__)
  kern_return_tkr;
  struct host_basic_infohostinfo;
  unsigned int64_tcount;

  count = HOST_BASIC_INFO_COUNT;
  kr = host_info(mach_host_self(), HOST_BASIC_INFO, (host_info_t)&hostinfo, &count);
  if(kr == KERN_SUCCESS) {
    cpuCount = hostinfo.avail_cpus;
  }
#if 0
#if defined(__WIN32) || defined(__WIN64)
  {
    SYSTEM_INFO    si;
    GetSystemInfo(&si);
    cpuCount = si.dwNumberOfProcessors;
  }
#endif
#endif
#endif

  assert(cpuCount > 0);
  return cpuCount;
}

/*
 * Alternative is
 *   <sched.h>
 *   CPU_COUNT (cpusetp)
 * It is available for glibc 2.6
 * See http://www.nabble.com/-gomp--Speed-up-and-improve-CPU-number-checking-t3681303.html
 *
 */


/**
 * The following code may work on FreeBSD.
 */
#if 0
#include <stdio.h>
#include <assert.h>
#include <sys/sysctl.h>

struct foo { const char *s;  int id; int val;  size_t len; };
struct foo data[] = {
  { "hw.ncpu",             HW_NCPU,     -1, sizeof(int) },
  { "hw.availcpu",         HW_AVAILCPU, -1, sizeof(int) },
  /*   { "hw.cpufrequency",     HW_, -1, sizeof(int) }, */ /*   { "hw.activecpu",        HW_, -1, sizeof(int) }, */
  /*   { "hw.physicalcpu",      HW_, -1, sizeof(int) }, */
  /*   { "hw.physicalcpu_max",  HW_, -1, sizeof(int) }, */
  /*   { "hw.logicalcpu",       HW_, -1, sizeof(int) }, */
  /*   { "hw.logicalcpu_max",   HW_, -1, sizeof(int) }, */
  /*   { "hw.cputype",          HW_, -1, sizeof(int) }, */
  /*   { "hw.cpusubtype",       HW_, -1, sizeof(int) }, */
  /*   { "hw.cpufrequency",     HW_, -1, sizeof(int) }, */
  /*   { "hw.cpufrequency_min", HW_, -1, sizeof(int) }, */
  /*   { "hw.cpufrequency_max", HW_, -1, sizeof(int) } */
};


int main() {
  size_t array_len = (sizeof(data)/sizeof(data[0]));
  size_t len = 2;
  int    mib[len];
  int    i;

  std::cout << "_SC_NPROCESSORS_ONLN: Number of logical processors is " 
    << sysconf(_SC_NPROCESSORS_ONLN) << std::endl;

  mib[0] = CTL_HW;

  for ( i = 0 ; i < array_len; i++ ) {
    mib[1] = data[i].id;

    printf( "**********\n%d: %s: ", i, data[i].s );
    sysctlnametomib( data[i].s, mib, &len );

    if ( sysctl( mib, len, &(data[i].val), &(data[i].len), NULL, 0) == -1 ) {
      perror( "sysctl" ); printf( "\n" );
    } else {
      assert( data[i].len > 0 );
      printf( "%d\n", data[i].val );
    }
  }
}

#endif

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

