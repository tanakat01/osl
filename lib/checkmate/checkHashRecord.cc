/* checkHashRecord.cc
 */
#include "osl/checkmate/checkHashRecord.h"
#ifdef CHECKMATE_DEBUG
#  include "osl/stat/ratio.h"
#endif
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
		     CheckMove *& bestChild)
{
  while (true)
  {
    const unsigned int result = 
      selectBestAttackMoveMain(childBestProofNumber,
			       childSecondBestProofNumber,
			       currentDisProofNumber,
			       childBestDisProofNumber, bestChild);
    if (! bestChild)
    {
      if ((bestResultInSolved == PawnCheckMate)
	  && (! filter.isTarget(MoveFlags::NoPromote)))
      {
	filter.addTarget(MoveFlags::NoPromote);
	continue;
      }
#ifdef CHECK_DELAY_UPWARDS
      if (! filter.isTarget(MoveFlags::Upward))
      {
	filter.addTarget(MoveFlags::Upward);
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
			 CheckMove*& bestChild)
{
  childBestProofNumber=BigProofNumber;
  childSecondBestProofNumber=BigProofNumber;
  currentDisProofNumber=0;
  childBestDisProofNumber=BigProofNumber;
  bestChild = 0;
  unsigned int sumProofs = 0;

  // TODO: targetUpwards でtemplate にして分けた方が良いか
  const bool targetUpwards = filter.isTarget(MoveFlags::Upward);
  for (CheckMoveList::iterator p=moves.begin(); p!=moves.end(); ++p)
  {
#ifdef CHECK_DELAY_UPWARDS
    if ((! targetUpwards) && (p->flags.isSet(MoveFlags::Upward)))
    {
      check_assert(p->record);
      const ProofDisProof& pdp = p->record->proofDisProof;
      if (getProof(pdp)==0)
      {
	if (! isPawnDropFoul(pdp, p->move))
	{
	  bestChild = &*p;
	  return 0;
	}
	else
	{
	  addToSolvedInAttack(*p, PawnCheckMate);
	}
      }
      continue;
    }
#endif
    if (! filter.isTarget(p->flags))
      continue;

    unsigned int childProof, childDisProof;
    if (p->record)
    {
      if (p->record->isVisited)
      {
	updateBestResultInSolvedAttack(LoopDetection);
	continue;		// GHI 回避のために p を捨てることはできない
      }
      if (targetUpwards && (distance > p->record->distance))
	distance = p->record->distance;

      const ProofDisProof& childProofDisProof = p->record->proofDisProof;
      childProof=getProof(childProofDisProof);
      childDisProof=getDisProof(childProofDisProof);
      if (childProof == 0)
      {
	if (! isPawnDropFoul(childProofDisProof, p->move))
	{
	  bestChild = &*p;
	  return 0;
	}
	else
	{
	  addToSolvedInAttack(*p, PawnCheckMate);
	  continue;
	}
      }
      else if (childDisProof == 0)
      {
	addToSolvedInAttack(*p, childProofDisProof);
	continue;
      }
#ifdef CHECK_DELAY_UPWARDS
      else if ((!targetUpwards) && (p->record->distance <= distance))
      {
	p->flags.set(MoveFlags::Upward);
	continue;
      }
#endif
    }
    else
    {
      childProof = p->hProof;
      childDisProof = p->hDisProof;
    }
    
    check_assert(childProof != 0);
    check_assert(childDisProof != 0);

    p->addCost(childProof,childDisProof);
    sumProofs += childProof;

    if (childProof <= childSecondBestProofNumber)
    {
      if ((childProof < childBestProofNumber)
	  || ((childProof == childBestProofNumber)
	      && (childDisProof < childBestDisProofNumber)))
      {
	bestChild=&*p;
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
    currentDisProofNumber 
      = add(childDisProof, currentDisProofNumber);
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
		      CheckMove *&bestChild)
{
  while (true)
  {
    const unsigned int result = 
      selectBestDefenseMoveMain(childBestDisProofNumber,
				childSecondBestDisProofNumber,
				currentProofNumber,
				childBestProofNumber,
				bestChild);
    if (! bestChild)
    {
#if 0
#ifdef CHECK_DELAY_UPWARDS
      if (! filter.isTarget(MoveFlags::Upward))
      {
	filter.addTarget(MoveFlags::Upward);
	useMaxInsteadOfSum = true;
	continue;
      }
#endif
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
			  CheckMove *&bestChild)
{
  // TODO: targetUpwards でtemplate にして分けた方が良いか
  const bool targetUpwards = filter.isTarget(MoveFlags::Upward);
  childBestDisProofNumber=BigProofNumber;
  childSecondBestDisProofNumber=BigProofNumber;
  currentProofNumber=0;
  childBestProofNumber=BigProofNumber;
  bestChild = 0;
  unsigned int sumDisProofs = 0;

  for (CheckMoveList::iterator p=moves.begin(); p!=moves.end(); ++p)
  {
#ifdef CHECK_DELAY_UPWARDS
    if ((! targetUpwards) && (p->flags.isSet(MoveFlags::Upward)))
    {
      check_assert(p->record);
      const ProofDisProof& pdp = p->record->proofDisProof;
      if ((getDisProof(pdp)==0) || p->record->isVisited) // 不詰
      {
	bestChild = &*p;
	return 0;
      }
      continue;
    }
#endif
    if (! filter.isTarget(p->flags))
      continue;

    unsigned int childProof, childDisProof;
    if (p->record)
    {
      if (distance > p->record->distance)
	distance = p->record->distance;

      const ProofDisProof& childProofDisProof = p->record->proofDisProof;
      childProof=getProof(childProofDisProof);
      childDisProof=getDisProof(childProofDisProof);

      if ((childDisProof==0) || p->record->isVisited) // 不詰
      {
	bestChild = &*p;
	return 0;
      }
      else if (childProof == 0) // 詰
      {
	addToSolvedInDefense(*p, p->record->proofDisProof);
	continue;
      }
#ifdef CHECK_DELAY_UPWARDS
      else if ((! targetUpwards) && (p->record->distance <= distance))
      {
	p->flags.set(MoveFlags::Upward);
	continue;
      }
#endif
    }
    else
    {
      childProof = p->hProof;
      childDisProof = p->hDisProof;
    }
    assert(childProof);
    assert(childDisProof);
    
    p->addCost(childProof, childDisProof);
    sumDisProofs += childDisProof;

    if ((childDisProof < childBestDisProofNumber)
	|| ((childDisProof == childBestDisProofNumber)
	    && (childProof < childBestProofNumber)))
    {
      bestChild = &*p;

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
      currentProofNumber = add(currentProofNumber, childProof);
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
#ifdef CHECKMATE_DEBUG
  static stat::Ratio ratio("propagateCheckMate");
#endif
  for (CheckHashRecordList::iterator p=moreProvableStates.begin();
       p!=moreProvableStates.end(); ++p)
  {
#ifdef CHECKMATE_DEBUG
    ratio.add(getProof((*p)->proofDisProof));
#endif    
    if (getProof((*p)->proofDisProof))
    {
      (*p)->finalByDominance = this;
      (*p)->bestMove = bestMove;
      (*p)->proofDisProof = proofDisProof;
    }
  }
}

void osl::checkmate::CheckHashRecord::propagateNoCheckMateRecursive()
{
#ifdef CHECKMATE_DEBUG
  static stat::Ratio ratio("propagateNoCheckMate");
#endif
  for (CheckHashRecordList::iterator p=lessProvableStates.begin();
       p!=lessProvableStates.end(); ++p)
  {
#ifdef CHECKMATE_DEBUG
    ratio.add(getDisProof((*p)->proofDisProof));
#endif    
    if (getDisProof((*p)->proofDisProof))
    {
      (*p)->finalByDominance = this;
      (*p)->proofDisProof = proofDisProof;
    }
  }
}

void osl::checkmate::CheckHashRecord::propagateProof(unsigned int proof)
{
#ifdef PROOF_NUMBER_PROPAGATE_BY_DOMINANCE
  for (CheckHashRecordList::iterator p=lessProvableStates.begin();
       p!=lessProvableStates.end(); ++p)
  {
    if ((*p)->isVisited)
      continue;
    const unsigned int pp = getProof((*p)->proofDisProof);
    {
      check_assert(pp);
      if (pp < proof)
	(*p)->proofDisProof 
	  = makeProofDisProof(proof, getDisProof((*p)->proofDisProof));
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
    if ((*p)->isVisited)
      continue;
    const ProofDisProof& pdp = (*p)->proofDisProof;
    const unsigned int pd = getDisProof(pdp);
    if (pd == 0)
    {
      check_assert(pdp == LoopDetection);
      continue;
    }
    if (pd < disProof)
    {
      (*p)->proofDisProof 
	= makeProofDisProof(getProof((*p)->proofDisProof), disProof);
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
      void printMoves(std::ostream& os, const CheckMoveList& moves)
      {
	if (moves.empty())
	  return;
	os << "moves size " << moves.size() << "\n";
	for (CheckMoveList::const_iterator p=moves.begin();
	     p!=moves.end(); ++p)
	{
	  os << "moves = " << p->move << " " << (int)p->flags.flags;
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

void osl::checkmate::CheckHashRecord::dump(int dumpDepth) const
{
  dump(std::cerr, dumpDepth);
}

void osl::checkmate::CheckHashRecord::dump(std::ostream& os, int dumpDepth) const
{
  os << "* CheckHashRecord::dump() " << this << " distance " << distance << " ";
  os << proofDisProof << "\n"
     << "bestMove " << &*(bestMove);
  if (bestMove)
    os << " " << bestMove->move << " " << bestMove->record;
  os << "\n";
  printMoves(os, moves);
  if (bestMove)
  {
    os <<dumpDepth << " " << bestMove->record << "\n";
    if ((dumpDepth > 0) && (bestMove->record))
      bestMove->record->dump(os, dumpDepth-1);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
