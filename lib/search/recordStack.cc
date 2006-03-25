/* recordStack.cc
 */
#include "osl/search/recordStack.h"

osl::search::
RecordStack::RecordStack()
  : root_record(0)
{
  clear();
}

osl::search::
RecordStack::RecordStack(RecordStack const& r)
  : data(),root_record(r.root_record)
{
  for(size_t i=0;i<r.size();i++)
    data.push_back(0);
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
