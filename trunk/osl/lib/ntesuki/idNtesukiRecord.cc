#include "osl/trace.h"
OSL_TRACE;

#include "osl/ntesuki/idNtesukiRecord.h"
#include <algorithm>

osl::ntesuki::IdNtesukiRecord::IdNtesukiRecord()
{
  std::fill(elements.begin(), elements.end(), newIdNtesukiUnknown(0));
}

