#include "osl/trace.h"
OSL_TRACE;

/* checkStack.cc
 */
#include "osl/checkmate/checkStack.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/record/csa.h"
#include <iostream>

osl::checkmate::CheckStackEntry::
CheckStackEntry(const CheckMove *nextMove, const char *name, 
		const CheckHashRecord *r, 
		const HashKey& h, const PathEncoding& path, 
		unsigned int proofLimit, unsigned int disproofLimit)
  : move(nextMove ? *nextMove : CheckMove()),
    name(name), record(r), hash(h), path(path), 
    proofLimit(proofLimit), disproofLimit(disproofLimit)
{
}


osl::checkmate::CheckStack::
~CheckStack()
{
}

osl::checkmate::CheckStack::const_iterator osl::checkmate::CheckStack::
findLoop(const CheckHashRecord *record) const
{
  for (const_iterator p=begin(); p!=end(); ++p)
  {
    if (p->record == record)
      return p;
  }
  return end();
}

osl::checkmate::CheckStack::const_iterator osl::checkmate::CheckStack::
findCover(Player attacker, const HashKey& hash, const CheckHashRecord *record) const
{
  for (const_iterator p=begin(); p!=end(); ++p)
  {
    assert(p->record);
    if (! p->hash.isSameBoard(hash))
      continue;
    if (p->record->blackStand().hasMoreThan(attacker, record->blackStand())
	&& (p->record->blackStand() != record->blackStand()))
      return p;
  }
  return end();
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
  csaShow(os, e.move.move);
  // os << e.move.move;
  os << " " << e.move.flags << " " << e.name << " " << e.record 
     << " " << e.path;
  if (e.proofLimit)
    os << " pl" << e.proofLimit;
  if (e.disproofLimit)
    os << " dl" << e.disproofLimit;
  if (e.record)
  {
    os << " depth " << e.record->distance
      // << " " << e.record->proofDisproof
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
    os << " p " << getProof(e.record->proofDisproof) 
       << " d " << getDisproof(e.record->proofDisproof)
       << " " << e.record->filter;
    if (e.record->finalByDominance())
      os << " dom by " << e.record->finalByDominance();
    if (e.record->proofSimulation)
      os << " sim-p " << e.record->proofSimulation;
    if (e.record->disproofSimulation)
      os << " sim-d " << e.record->disproofSimulation;
    if (! e.record->twins.empty())
    {
      os << " twins " << e.record->twins.size();
      for (TwinList::const_iterator p=e.record->twins.begin();
	   p!=e.record->twins.end(); ++p)
      {
	os << " " << p->path << " ";
	csaShow(os, p->move.move);
      }
    }
  }
  return os;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
