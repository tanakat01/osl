/* checkHashRecord.cc
 */
#include "osl/checkmate/checkHashRecord.h"
#include <iostream>

static const unsigned int check_extra_limit_max = 8u;

osl::checkmate::CheckHashRecord::
~CheckHashRecord()
{
}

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
      if (! p->record)
	goto next;
      
      {
	const ProofDisProof& pdp = p->record->proofDisProof;
	if (((getDisProof(pdp) == 0) && (pdp == PawnCheckMate))
	    || ((getProof(pdp) == 0) && isPawnDropFoul(pdp, p->move)))
	{
	  // 打不詰
	  hasPawnCheckMate = true;
	  solvedMoves.splice(solvedMoves.begin(), moves, p);
	}
	else if (getDisProof(pdp) == 0) // 不詰
	{
	  solvedMoves.splice(solvedMoves.begin(), moves, p);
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
      }
    next:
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
    if (p->record && p->record->isVisited)
      continue;

    const Move move=p->move;
    unsigned int childProof, childDisProof;

    if (p->record)
    {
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

    }
    else
    {
      childProof = p->hProof;
      childDisProof = p->hDisProof;
    }
    
    assert(childProof != 0);
    assert(childDisProof != 0);

    p->addCost(childProof,childDisProof);
    sumProofs += childProof;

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
#if 0
    // 見込みの少ない合流ノードは軽視する
    if (p->record && (this != p->record->parent))
      currentDisProofNumber 
	= add(childDisProof, currentDisProofNumber/2);
    else
#endif
      currentDisProofNumber 
	= add(childDisProof, currentDisProofNumber);
  }

  for (CheckMoveList::iterator p=upwardMoves.begin(); 
       p!=upwardMoves.end(); ++p)
  {
    assert(p->record);
    const ProofDisProof& childProofDisProof = p->record->proofDisProof;
    const unsigned int childProof=getProof(childProofDisProof);
    if ((childProof==0)
	&& (! isPawnDropFoul(childProofDisProof, p->move)))
    {
      bestChild = p;
      return 0;
    }
  }
#ifdef CHECK_EXTRA_LIMIT
  // (分母が)いい加減な平均
  const unsigned int proofAverage = 
    1 + (sumProofs / (moves.size()+1)); // guard against div by 0 
  return std::min(check_extra_limit_max, proofAverage);
#else
  return 0;
#endif
}

unsigned int osl::checkmate::CheckHashRecord::
selectBestDefenseMove(unsigned int& childBestDisProofNumber,
		      unsigned int& childSecondBestDisProofNumber,
		      unsigned int& currentProofNumber,
		      unsigned int& childBestProofNumber,
		      CheckMoveList::iterator& bestChild)
{
  while (true)
  {
    const unsigned int result = 
      selectBestDefenseMoveMain(childBestDisProofNumber,
				childSecondBestDisProofNumber,
				currentProofNumber,
				childBestProofNumber,
				bestChild);
    if (bestChild == moves.end())
    {
#ifdef CHECK_DELAY_UPWARDS
      if (! upwardMoves.empty())
      {
	for (CheckMoveList::const_iterator p=upwardMoves.begin(); 
	     p!=upwardMoves.end(); ++p)
	{
	  if (distance > p->record->distance)
	    distance = p->record->distance;
	}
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
selectBestDefenseMoveMain(unsigned int& childBestDisProofNumber,
			  unsigned int& childSecondBestDisProofNumber,
			  unsigned int& currentProofNumber,
			  unsigned int& childBestProofNumber,
			  CheckMoveList::iterator& bestChild)
{
  {
    const bool skipUpwardCheck = 
      upwardMoves.empty() && useMaxInsteadOfSum;
    // cleanup of moves
    CheckMoveList::iterator p=moves.begin();
    while (p != moves.end())
    {
      CheckMoveList::iterator nextP = p;
      ++nextP;
      if (! p->record)
	goto next;

      if (getProof(p->record->proofDisProof) == 0) // 詰
      {
	if (p->record->proofDisProof == CheckMate)
	  hasCheckMate = true;
	solvedMoves.splice(solvedMoves.begin(), 
			   moves, p);
      }
#ifdef CHECK_DELAY_UPWARDS
      else if ((! skipUpwardCheck) && (p->record->distance <= distance))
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
    next:
      p = nextP;
    }
  }

  childBestDisProofNumber=BigProofNumber;
  childSecondBestDisProofNumber=BigProofNumber;
  currentProofNumber=0;
  childBestProofNumber=BigProofNumber;
  bestChild = moves.end();
  unsigned int sumDisProofs = 0;
  for (CheckMoveList::iterator p=moves.begin(); 
       p!=moves.end(); ++p)
  {
    unsigned int childProof, childDisProof;

    if (p->record)
    {
      const ProofDisProof& childProofDisProof = p->record->proofDisProof;
      childProof=getProof(childProofDisProof);
      childDisProof=getDisProof(childProofDisProof);

      if ((childDisProof==0) || p->record->isVisited)
      {
	bestChild=p; // 合流があるとここで不詰が分かる場合がある
	return 0;
      }
    }
    else
    {
      childProof = p->hProof;
      childDisProof = p->hDisProof;
    }

    if (childProof != 0)
    {
      p->addCost(childProof, childDisProof);
      sumDisProofs += childDisProof;
    }

    if ((childDisProof < childBestDisProofNumber)
	|| ((childDisProof == childBestDisProofNumber)
	    && (childProof < childBestProofNumber)))
    {
      bestChild=p;

      childSecondBestDisProofNumber=childBestDisProofNumber;
      childBestDisProofNumber=childDisProof;
      childBestProofNumber=childProof;
      currentProofNumber = add(currentProofNumber, childProof);
    }
    else if (childDisProof < childSecondBestDisProofNumber)
    {
      childSecondBestDisProofNumber=childDisProof;
      currentProofNumber = add(currentProofNumber, childProof);
    }
    else 
    {
#if 0
      if (p->record && (this != p->record->parent))
	currentProofNumber = add(currentProofNumber, childProof/2);
      else
#endif
	currentProofNumber = add(currentProofNumber, childProof);
    }
  }

  for (CheckMoveList::iterator p=upwardMoves.begin(); 
       p!=upwardMoves.end(); ++p)
  {
    assert(p->record);
    const ProofDisProof& childProofDisProof = p->record->proofDisProof;
    const unsigned int childDisProof=getDisProof(childProofDisProof);
    if ((childDisProof==0) || p->record->isVisited)
    {
      bestChild = p;
      return 0;
    }
  }

#ifdef CHECK_EXTRA_LIMIT
  const unsigned int disProofAverage
    = 1 + (sumDisProofs / (moves.size() +1)); // guard against div by 0 
  return std::min(check_extra_limit_max, disProofAverage);
#else
  return 0;
#endif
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

namespace osl
{
  namespace checkmate
  {
    namespace
    {
      void printMoves(std::ostream& os, const char *title, 
		      const CheckMoveList& moves)
      {
	if (moves.empty())
	  return;
	os << title << " size " << moves.size() << "\n";
	for (CheckMoveList::const_iterator p=moves.begin();
	     p!=moves.end(); ++p)
	{
	  os << "moves = " << p->move;
	  if (p->record)
	  {
	    os << " " << p->record->proofDisProof
	       << " " << p->record << " parent " << p->record->parent;
	  }
	  os << "\n";
	}
      }
    }
  } // checkmate
} // namespace osl

void osl::checkmate::CheckHashRecord::dump(std::ostream& os, int dumpDepth) const
{
  os << "* CheckHashRecord::dump() " << this << " distance " << distance << " ";
  os << proofDisProof << "\n"
     << "bestMove " << &*(bestMove) << " " << bestMove->move << " " << bestMove->record << "\n";
  printMoves(os, "moves", moves);
  printMoves(os, "noPromoteMoves", noPromoteMoves);
  printMoves(os, "interposeMoves", interposeMoves);
  printMoves(os, "solvedMoves", solvedMoves);
  printMoves(os, "upwardMoves", upwardMoves);
  os <<dumpDepth << " " << bestMove->record << "\n";
  if ((dumpDepth > 0) && (bestMove->record))
    bestMove->record->dump(os, dumpDepth-1);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
