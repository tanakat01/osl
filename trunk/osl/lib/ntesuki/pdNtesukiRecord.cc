#include "osl/ntesuki/pdNtesukiRecord.h"
#include <algorithm>

osl::ntesuki::PdNtesukiRecord::PdNtesukiRecord(const Position& last_to,
					       signed short distance,
					       const HashKey& key)
  : visited(false), lastTo(last_to), bestMove(Move::INVALID()),
    distance(distance), key(key)
{
  std::fill(elements.begin(), elements.end(), ProofDisproof(1, 1));
}

