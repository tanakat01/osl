#include "osl/ntesuki/pdNtesukiRecord.h"
#include <algorithm>

osl::ntesuki::PdNtesukiRecord::PdNtesukiRecord(const Position& last_to, signed short distance)
  : visited(false), last_to(last_to), best_move(Move::PASS()), distance(distance)
{
  std::fill(elements.begin(), elements.end(), ProofDisproof(1, 1));
}

