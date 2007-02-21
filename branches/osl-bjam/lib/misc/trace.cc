/* trace.cc
 */
#include "osl/misc/trace.h"
#ifdef OSL_STATIC_INITIALIZER_TRACE
#  include <iostream>
#endif

osl::misc::StaticInitializeTracer::
StaticInitializeTracer(const char *
#ifdef OSL_STATIC_INITIALIZER_TRACE
		       filename
#endif
  )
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
