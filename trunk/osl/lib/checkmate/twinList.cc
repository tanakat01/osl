#include "osl/trace.h"
OSL_TRACE;

/* twinList.cc
 */
#include "osl/checkmate/twinList.h"

void osl::checkmate::
TwinList::clear()
{
  slist<TwinEntry>::clear();
  size_cache = 0;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
