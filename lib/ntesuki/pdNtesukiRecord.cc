#include "osl/ntesuki/pdNtesukiRecord.h"
#include <algorithm>

osl::ntesuki::PdNtesukiRecord::PdNtesukiRecord(const Position& last_to,
					       signed short distance,
					       const HashKey& key)
  : visited(false), lastTo(last_to), 
    distance(distance), key(key)
{
  std::fill(elements.begin(), elements.end(), ProofDisproof(1, 1));
  //std::fill(best_move.begin(), best_move.end(), NtesukiMove());
  std::fill(best_move.begin(), best_move.end(), Move::INVALID());
}

