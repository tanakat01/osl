#include "osl/ntesuki/ntesukiRecord.h"
#include <algorithm>

osl::ntesuki::NtesukiRecord::NtesukiRecord()
{
  std::fill(elements.begin(), elements.end(), newNtesukiUnkown(0));
}

