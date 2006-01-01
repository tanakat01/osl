/* recordStack.cc
 */
#include "osl/search/recordStack.h"

osl::search::
RecordStack::RecordStack()
  : root_record(0)
{
  clear();
}

void osl::search::
RecordStack::clear()
{
  data.clear();
  push(&root_record); 
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
