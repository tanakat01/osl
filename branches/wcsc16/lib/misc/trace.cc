/* trace.cc
 */
#include "osl/misc/trace.h"
#ifdef OSL_STATIC_INITIALIZER_TRACE
#  include <iostream>
#endif

osl::misc::StaticInitializeTracer::
StaticInitializeTracer(const char *filename)
{
#ifdef OSL_STATIC_INITIALIZER_TRACE
  std::cerr << "init " << filename << "\n";
#endif
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
