#include "osl/trace.h"
OSL_TRACE;

/* twinList.cc
 */
#include "osl/checkmate/twinList.h"

size_t osl::checkmate::
TwinList::size() const
{
  return slist<TwinEntry>::size();
}

void osl::checkmate::
TwinList::clear()
{
  slist<TwinEntry>::clear();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
