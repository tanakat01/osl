/* trace.cc
 */
#include "osl/trace.h"
#ifndef OSL_STATIC_INITIALIZER_TRACE
#  include <iostream>
#endif

osl::StaticInitializeTracer::
StaticInitializeTracer(const char *filename)
{
#ifndef OSL_STATIC_INITIALIZER_TRACE
  std::cerr << "init " << filename << "\n";
#endif
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
