/* recordStack.cc
 */
#include "osl/search/recordStack.h"

osl::search::SimpleHashRecord * osl::search::RecordStack::null_record=0;

osl::search::
RecordStack::RecordStack() 
{
  clear();
}

void osl::search::
RecordStack::clear()
{
  push(&null_record); 
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
