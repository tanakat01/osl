/* trace.cc
 */
#include "osl/trace.h"
#ifndef NDEBUG
#  include <iostream>
#endif

osl::StaticInitializeTracer::
StaticInitializeTracer(const char *filename)
{
#ifndef NDEBUG
  std::cerr << "init " << filename << "\n";
#endif
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
