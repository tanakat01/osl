/* checkStack.cc
 */
#include "osl/checkmate/checkStack.h"
#include "osl/checkmate/checkHashRecord.h"
#include <iostream>

osl::checkmate::CheckStackEntry::
CheckStackEntry(const CheckMove *nextMove,
		const char *name, 
		const CheckHashRecord *r, 
		unsigned int proofLimit, 
		unsigned int disProofLimit)
  : move(nextMove ? nextMove->move : MOVE_INVALID),
    name(name), record(r), 
    proofLimit(proofLimit), disProofLimit(disProofLimit)
{
}

std::ostream& osl::checkmate::
operator<<(std::ostream& os, const CheckStack& s)
{
  for (size_t i=0; i<s.size(); ++i)
  {
    std::cerr << i << " " << s[i] << "\n";
  }
  return os;
}

std::ostream& osl::checkmate::
operator<<(std::ostream& os, const CheckStackEntry& e)
{
  csaShow(os, e.move);
  os << " " << e.name << " " << e.record
     << " p" << e.proofLimit << " d" << e.disProofLimit;
  if (e.record)
  {
    os << " depth " << e.record->distance
      // << " " << e.record->proofDisProof
       << " m " << e.record->moves.size();
#if 0
      // TODO: ∆‚Ãı
       << " s " << e.record->solvedMoves.size()
       << " u " << e.record->upwardMoves.size();
    if (e.record->interposeMoves.size())
      os << " i " << e.record->interposeMoves.size();
    if (e.record->noPromoteMoves.size())
      os << " n " << e.record->noPromoteMoves.size();
#endif
  }
  return os;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
