#include "osl/ntesuki/pdNtesukiRecord.h"
#include <algorithm>

osl::ntesuki::PdNtesukiRecord::PdNtesukiRecord(const Position& last_to, signed short distance)
  : visited(false), lastTo(last_to), bestMove(Move::INVALID()), distance(distance)
{
  std::fill(elements.begin(), elements.end(), ProofDisproof(1, 1));
}

