#include "osl/trace.h"
OSL_TRACE;

#include "osl/ntesuki/ntesukiRecord.h"
#include <algorithm>

osl::ntesuki::NtesukiRecord::NtesukiRecord()
{
  std::fill(elements.begin(), elements.end(), newNtesukiUnknown(0));
}

