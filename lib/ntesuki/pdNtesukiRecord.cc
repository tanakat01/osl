#include "osl/trace.h"
OSL_TRACE;

#include "osl/ntesuki/pdNtesukiRecord.h"
#include <algorithm>

osl::ntesuki::PdNtesukiRecord::PdNtesukiRecord()
  : visited(false)
{
  std::fill(elements.begin(), elements.end(), makeProofDisproof(1, 1));
}

