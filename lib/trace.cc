/* trace.cc
 */
#include "osl/trace.h"
#ifndef RELEASE
#  include <iostream>
#endif

osl::StaticInitializeTracer::
StaticInitializeTracer(const char *filename)
{
#ifndef RELEASE
  std::cerr << "init " << filename << "\n";
#endif
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
