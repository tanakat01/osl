#include "osl/ntesuki/pdNtesukiRecord.h"
#include <algorithm>

osl::ntesuki::PdNtesukiRecord::PdNtesukiRecord()
  : visited(false)
{
  std::fill(elements.begin(), elements.end(), ProofDisproof(1, 1));
}

