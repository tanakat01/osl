/* checkHashRecord.cc
 */
#include "osl/checkmate/checkHashRecord.h"
#include <iostream>

unsigned int osl::checkmate::CheckHashRecord::
selectBestAttackMove(unsigned int& childBestProofNumber,
		     unsigned int& childSecondBestProofNumber,
		     unsigned int& currentDisProofNumber,
		     unsigned int& childBestDisProofNumber,
		     CheckMoveList::iterator& bestChild)
{
  while (true)
  {
    const unsigned int result = 
      selectBestAttackMoveMain(childBestProofNumber,
			       childSecondBestProofNumber,
			       currentDisProofNumber,
			       childBestDisProofNumber, bestChild);
    if (bestChild == moves.end())
    {
#ifdef CHECK_DELAY_UPWARDS
      if (! upwardMoves.empty())
      {
	for (CheckMoveList::iterator p=upwardMoves.begin();
	     p!=upwardMoves.end(); ++p)
	  if (distance > p->record->distance)
	    distance = p->record->distance;
	moves.splice(moves.begin(), upwardMoves);
	useMaxInsteadOfSum = true;
	continue;
      }
#endif
    }
    return result;
  }
}

unsigned int osl::checkmate::CheckHashRecord::
selectBestAttackMoveMain(unsigned int& childBestProofNumber,
			 unsigned int& childSecondBestProofNumber,
			 unsigned int& currentDisProofNumber,
			 unsigned int& childBestDisProofNumber,
			 CheckMoveList::iterator& bestChild)
{
  {
    // cleanup of moves
    CheckMoveList::iterator p=moves.begin();
    const bool skipUpwardCheck = 
      upwardMoves.empty() && useMaxInsteadOfSum;
    while (p != moves.end())
    {
      CheckMoveList::iterator nextP = p;
      ++nextP;
      assert(p->record);
      if (((getDisProof(p->record->proofDisProof) == 0) // 不詰か打不詰
	   && (p->record->proofDisProof == PawnCheckMate))
	  || ((getProof(p->record->proofDisProof) == 0)
	      && isPawnDropFoul(p->record->proofDisProof, 
				p->move)))
      {
	hasPawnCheckMate = true;
	solvedMoves.splice(solvedMoves.begin(), 
			   moves, p);
      }
#ifdef CHECK_DELAY_UPWARDS
      else if ((! skipUpwardCheck)
	       && (p->record->distance <= distance))
      {
	upwardMoves.splice(upwardMoves.begin(), 
			   moves, p);
      }
#endif
      else if ((p->record->isConfluence) // 合流は後回し
	       && (nextP != moves.end())
	       && nextP->record && (! nextP->record->isConfluence))
      {
	moves.splice(moves.end(), moves, p);
      }
      p = nextP;
    }
  }

  childBestProofNumber=BigProofNumber;
  childSecondBestProofNumber=BigProofNumber;
  currentDisProofNumber=0;
  childBestDisProofNumber=BigProofNumber;
  bestChild = moves.end();
  unsigned int sumProofs = 0;
  for (CheckMoveList::iterator p=moves.begin(); 
       p!=moves.end(); ++p)
  {
    const Move move=p->move;
    unsigned int childProof, childDisProof;

    const ProofDisProof& childProofDisProof = p->record->proofDisProof;
    childProof=getProof(childProofDisProof);
    childDisProof=getDisProof(childProofDisProof);
    if (childProof==0)
    {
      assert(! isPawnDropFoul(childProofDisProof, move));
      // 合流があって別のルートで詰と分かった場合
      bestChild = p;
      return 0;
    }

    assert(childProof != 0);
    if (childDisProof != 0)
    {
      p->addCost(childProof,childDisProof);
      sumProofs += childProof;
    }

    if (childProof <= childSecondBestProofNumber)
    {
      if ((childProof < childBestProofNumber)
	  || ((childProof == childBestProofNumber)
	      && (childDisProof < childBestDisProofNumber)))
      {
	bestChild=p;
	childSecondBestProofNumber=childBestProofNumber;
	childBestProofNumber=childProof;
	childBestDisProofNumber=childDisProof;
      }
      else
      {
	childSecondBestProofNumber=childProof;
      }
      currentDisProofNumber 
	= add(childDisProof, currentDisProofNumber);
      continue;
    }
    // 見込みの少ない合流ノードは当面無視する
    if (this != p->record->parent)
      currentDisProofNumber 
	= add(childDisProof, currentDisProofNumber);
  }

  for (CheckMoveList::iterator p=upwardMoves.begin(); 
       p!=upwardMoves.end(); ++p)
  {
    if (p->record)
    {
      const ProofDisProof& childProofDisProof = p->record->proofDisProof;
      const unsigned int childProof=getProof(childProofDisProof);
      if ((childProof==0)
	  && (! isPawnDropFoul(childProofDisProof, p->move)))
      {
	bestChild = p;
	return 0;
      }
    }
  }
  // (分母が)いい加減な平均
  const unsigned int proofAverage = 
    std::max((size_t)1u, sumProofs / (moves.size()+1)); // guard against div by 0 
  return proofAverage;
}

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
