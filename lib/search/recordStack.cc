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
  : root_record(r.root_record)
{
  clear();
  for(size_t i=1;i<r.size();i++)
    data.push_back(r.data[i]);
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
