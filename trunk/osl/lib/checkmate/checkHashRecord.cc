/* checkHashRecord.cc
 */
#include "osl/checkmate/checkHashRecord.h"
#include <iostream>

void osl::checkmate::CheckHashRecord::propagateCheckMateRecursive()
{
#ifdef CHECK_PROPAGATE_BY_DOMINANCE
  // std::cerr << "prop check " << this << "\n";
  for (CheckHashRecordList::iterator p=moreProvableStates.begin();
       p!=moreProvableStates.end(); ++p)
  {
    if (getProof((*p)->proofDisProof))
    {
      (*p)->finalByDominance = this;
      (*p)->bestMove = bestMove;
      (*p)->propagateCheckMate(proofDisProof);
    }
  }
  // std::cerr << "prop check done\n";
#endif
}

void osl::checkmate::CheckHashRecord::propagateNoCheckMateRecursive()
{
#ifdef CHECK_PROPAGATE_BY_DOMINANCE
  for (CheckHashRecordList::iterator p=lessProvableStates.begin();
       p!=lessProvableStates.end(); ++p)
  {
    if (getDisProof((*p)->proofDisProof))
    {
      (*p)->finalByDominance = this;
      (*p)->propagateNoCheckMate(proofDisProof);
    }
  }
#endif
}

void osl::checkmate::CheckHashRecord::propagateProof(unsigned int proof)
{
#ifdef PROOF_NUMBER_PROPAGATE_BY_DOMINANCE
  for (CheckHashRecordList::iterator p=lessProvableStates.begin();
       p!=lessProvableStates.end(); ++p)
  {
    const unsigned int pp = getProof((*p)->proofDisProof);
    if (pp && (pp < proof))
    {
      if (! (*p)->isVisited)
	(*p)->proofDisProof 
	  = makeProofDisProof(proof, getDisProof((*p)->proofDisProof));
      (*p)->propagateProof(proof);
    }
  }
#endif
}

void osl::checkmate::CheckHashRecord::propagateDisProof(unsigned int disProof)
{
#ifdef PROOF_NUMBER_PROPAGATE_BY_DOMINANCE
  for (CheckHashRecordList::iterator p=moreProvableStates.begin();
       p!=moreProvableStates.end(); ++p)
  {
    const unsigned int pd = getDisProof((*p)->proofDisProof);
    if (pd && (pd < disProof))
    {
      if (! (*p)->isVisited)
	(*p)->proofDisProof 
	  = makeProofDisProof(getProof((*p)->proofDisProof), disProof);
      (*p)->propagateDisProof(disProof);
    }
  }
#endif
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
