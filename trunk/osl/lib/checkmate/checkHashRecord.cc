/* checkHashRecord.cc
 */
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/sameBoardList.h"
// TODO: PAWN_CHECKMATE_SENSITIVE, DELAY_SACRIFICE のためだけなので分離
#include "osl/checkmate/checkMoveGenerator.h"
#ifdef CHECKMATE_DEBUG
#  include "osl/stat/ratio.h"
#endif
#include <iostream>

/** 定義すると局面の優越関係を記憶し，詰/不詰だけでなく証明数を伝播させる */
#define PROOF_NUMBER_PROPAGATE_BY_DOMINANCE

static const unsigned int check_extra_limit_max = 8u;

namespace osl
{
  namespace checkmate
  {
    // explicit instantiation
    template void CheckHashRecord::propagateCheckMateRecursive<BLACK>();
    template void CheckHashRecord::propagateCheckMateRecursive<WHITE>();
    template void CheckHashRecord::propagateNoCheckMateRecursive<BLACK>();
    template void CheckHashRecord::propagateNoCheckMateRecursive<WHITE>();

    // これを越えるようだとallocator の調整が必要
    // opteron では越える
//    BOOST_STATIC_ASSERT(sizeof(CheckHashRecord) + sizeof(int)*6 
//			+ sizeof(void*) <= 128);
  }
}

osl::checkmate::CheckHashRecord::
~CheckHashRecord()
{
  if (finalByDominance)
    assert(finalByDominance->finalByDominance == 0);
  assert(proofDisProof != LoopDetection);
}

unsigned int osl::checkmate::CheckHashRecord::
selectBestAttackMove(const PathEncoding& path,
		     unsigned int& childBestProofNumber,
		     unsigned int& childSecondBestProofNumber,
		     unsigned int& currentDisProofNumber,
		     unsigned int& childBestDisProofNumber,
		     ProofDisProof& bestResultInSolved,
		     CheckMove *& bestChild)
{
#ifdef DELAY_SACRIFICE
  if ((! filter.isTarget(MoveFlags::Sacrifice))
      && (getProof(proofDisProof) > 8))	// ここの数字次第で208辺りがこける
    filter.addTarget(MoveFlags::Sacrifice);
#endif
  while (true)
  {
    const unsigned int result = 
      selectBestAttackMoveMain(path, childBestProofNumber,
			       childSecondBestProofNumber,
			       currentDisProofNumber,
			       childBestDisProofNumber, 
			       bestResultInSolved, bestChild);
    if (! bestChild)
    {
#ifdef DELAY_SACRIFICE
      if (! filter.isTarget(MoveFlags::Sacrifice))
      {
	filter.addTarget(MoveFlags::Sacrifice);
	continue;
      }
#endif
      if ((this->bestResultInSolved == PawnCheckMate)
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
    else
    {
      if (bestChild->record)
	check_assert(! bestChild->findLoop(path));
    }
    return result;
  }
}

unsigned int osl::checkmate::CheckHashRecord::
selectBestAttackMoveMain(const PathEncoding& path,
			 unsigned int& childBestProofNumber,
			 unsigned int& childSecondBestProofNumber,
			 unsigned int& currentDisProofNumber,
			 unsigned int& childBestDisProofNumber,
			 ProofDisProof& bestResultInSolved,
			 CheckMove*& bestChild)
{
  childBestProofNumber=BigProofNumber;
  childSecondBestProofNumber=BigProofNumber;
  currentDisProofNumber=0;
  childBestDisProofNumber=BigProofNumber;
  bestResultInSolved = this->bestResultInSolved;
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
#ifdef PROOF_NUMBER_PROPAGATE_BY_DOMINANCE
      if (p->record->sameBoards && (! isFinal(p->record->proofDisProof))
	  && (! p->record->isVisited) && (! p->findLoop(path)))
	p->record->sameBoards->updateSlow<false>(getPlayer(p->move), *p->record, 
						 PathEncoding(path, p->move));
#endif      
      const TwinEntry *loopDetected = p->findLoop(path);
      if (loopDetected)
      {
#ifdef PAWN_CHECKMATE_SENSITIVE
	if ((this->bestResultInSolved != PawnCheckMate)
	    && loopDetected->move.record
	    && (loopDetected->move.record->bestResultInSolved == PawnCheckMate))
	{
	  this->bestResultInSolved 
	    = betterForAttack(this->bestResultInSolved, PawnCheckMate);
	}
#endif
#ifdef CHECK_ABSORB_LOOP
	if (loopDetected->loopTo == this)
	{
	  p->flags.set(MoveFlags::Solved);
	  this->bestResultInSolved = betterForAttack(this->bestResultInSolved, NoCheckMate);
	  continue;
	}
#endif
	bestResultInSolved = betterForAttack(bestResultInSolved, LoopDetection);
	continue;
      }
      if (p->record->isVisited)
      {
	if (p->record->proofDisProof == PawnCheckMate)
	  this->bestResultInSolved 
	    = betterForAttack(this->bestResultInSolved, PawnCheckMate);
	bestResultInSolved = betterForAttack(bestResultInSolved, LoopDetection);
	continue;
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
	check_assert(childProofDisProof != LoopDetection);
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

  bestResultInSolved
    = betterForAttack(bestResultInSolved, this->bestResultInSolved);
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
selectBestDefenseMove(const PathEncoding& path,
		      unsigned int& childBestDisProofNumber,
		      unsigned int& childSecondBestDisProofNumber,
		      unsigned int& currentProofNumber,
		      unsigned int& childBestProofNumber,
		      ProofDisProof& bestResultInSolved,
		      CheckMove *&bestChild)
{
  // TODO: targetUpwards でtemplate にして分けた方が良いか
  const bool targetUpwards = filter.isTarget(MoveFlags::Upward);
  childBestDisProofNumber=BigProofNumber;
  childSecondBestDisProofNumber=BigProofNumber;
  currentProofNumber=0;
  childBestProofNumber=BigProofNumber;
  bestChild = 0;
  bestResultInSolved = this->bestResultInSolved;
  unsigned int sumDisProofs = 0;

  for (CheckMoveList::iterator p=moves.begin(); p!=moves.end(); ++p)
  {
#ifdef CHECK_DELAY_UPWARDS
    if ((! targetUpwards) && (p->flags.isSet(MoveFlags::Upward)))
    {
      check_assert(p->record);
      const ProofDisProof& pdp = p->record->proofDisProof;
      if ((getDisProof(pdp)==0) || p->record->isVisited // 不詰
	  || p->findLoop(path))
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
#ifdef PROOF_NUMBER_PROPAGATE_BY_DOMINANCE
      if (p->record->sameBoards && (! isFinal(p->record->proofDisProof))
	  && (! p->record->isVisited) && (! p->findLoop(path)))
      {
	p->record->sameBoards->updateSlow<true>(alt(getPlayer(p->move)), *p->record, 
						PathEncoding(path, p->move));
      }
#endif      
      if (targetUpwards && (distance > p->record->distance))
	distance = p->record->distance;

      const ProofDisProof& childProofDisProof = p->record->proofDisProof;
      childProof=getProof(childProofDisProof);
      childDisProof=getDisProof(childProofDisProof);

      if ((childDisProof==0) || p->record->isVisited // 不詰
	  || p->findLoop(path))
      {
	bestChild = &*p;
	return 0;
      }
      else if (childProof == 0) // 詰
      {
	addToSolvedInDefense(*p, childProofDisProof);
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

  bestResultInSolved 
    = betterForDefense(bestResultInSolved, this->bestResultInSolved);
#ifdef CHECK_EXTRA_LIMIT
  const unsigned int disProofAverage
    = 1 + (sumDisProofs / (moves.size() +1)); // guard against div by 0 
  return std::min(check_extra_limit_max, disProofAverage);
#else
  return 0;
#endif
}

template <osl::Player Attacker>
void osl::checkmate::CheckHashRecord::propagateCheckMateRecursive()
{
#ifdef CHECKMATE_DEBUG
  static stat::Ratio ratio("propagateCheckMate");
  if ((! moves.empty()) && (getPlayer(moves.begin()->move) == Attacker))
  {
    // or-node
    check_assert(hasBestMove());
  }
#endif
  check_assert(finalByDominance == 0);
  for (SameBoardList::iterator p=sameBoards->begin(); p!=sameBoards->end(); ++p)
  {
    if (p->blackStand == blackStand)
      continue;
    if (p->blackStand.template hasMoreThan<Attacker>(blackStand))
    {
#ifdef CHECKMATE_DEBUG
      ratio.add(getProof(p->proofDisProof));
#endif    
      check_assert(getDisProof(p->proofDisProof) || 
		   (p->proofDisProof==LoopDetection)); // GHI
      if (getProof(p->proofDisProof))
      {
	check_assert(p->finalByDominance == 0);
	p->finalByDominance = this;
	p->bestMove = bestMove;
	p->proofDisProof = proofDisProof;
      }
    }
    else
    {
      // TODO: 本当はsimulation でなくて証明駒で充分
#ifdef CHECKMATE_DEBUG
      if (! isFinal(p->proofDisProof))
#endif
	p->proofSimulation = this;
    }
  }
}

template <osl::Player Attacker>
void osl::checkmate::CheckHashRecord::propagateNoCheckMateRecursive()
{
#ifdef CHECKMATE_DEBUG
  static stat::Ratio ratio("propagateNoCheckMate");
#endif
  check_assert(finalByDominance == 0);
  check_assert(proofDisProof != LoopDetection);
  for (SameBoardList::iterator p=sameBoards->begin(); p!=sameBoards->end(); ++p)
  {
    if (p->blackStand == blackStand)
      continue;
    if (blackStand.template hasMoreThan<Attacker>(p->blackStand))
    {
#ifdef CHECKMATE_DEBUG
      ratio.add(getDisProof(p->proofDisProof));
#endif    
      check_assert(getProof(p->proofDisProof));
      if (getDisProof(p->proofDisProof))
      {
	check_assert((p->finalByDominance == 0) || (p->dump(), 0));
	p->finalByDominance = this;
	p->bestMove = bestMove;
	p->proofDisProof = proofDisProof;
	p->twins.clear();
      }
    }
    else
    {
      // TODO: LoopDetection 以外はsimulation でなくて反証駒で充分
#ifdef CHECKMATE_DEBUG
      if (! isFinal(p->proofDisProof))
#endif
	p->disproofSimulation = this;
    }
  }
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
	  os << "moves " << p->flags << " " << p->move;
	  if (p->record)
	  {
	    os << " " << p->record->proofDisProof
	       << " " << p->record << " parent " << p->record->parent;
	  }
	  os << "\n";
	}
      }
      void printTwins(std::ostream& os, const TwinList& twins)
      {
	if (twins.empty())
	  return;
	os << "twins size " << twins.size() << "\n";
	for (TwinList::const_iterator p=twins.begin(); p!=twins.end(); ++p)
	{
	  os << "twins " << p->path << " " << p->move.move 
	     << " loopTo " << p->loopTo;
	  if (p->move.record)
	  {
	    os << " " << p->move.record->proofDisProof
	       << " " << p->move.record
	       << " #next-twins " << p->move.record->twins.size();
	  }
	  os << "\n";
	}
      }
    }
  } // checkmate
} // namespace osl

void osl::checkmate::CheckHashRecord::dump(int dump_depth) const
{
  dump(std::cerr, dump_depth);
}

void osl::checkmate::CheckHashRecord::dump(std::ostream& os, int dump_depth) const
{
  if (dump_depth <= 0)
    return;
  os << "+ CheckHashRecord::dump(" << dump_depth << ") "
     << this << " distance " << distance << " ";
  os << proofDisProof << " " << filter;
  if (isFinal(proofDisProof))
    os << " " << bestResultInSolved;
  os << "\n"
     << " bestMove " << &*(bestMove);
  if (bestMove)
    os << " " << bestMove->move << " " << bestMove->record;
  os << "\n";
  if (finalByDominance)
  {
    os << "--- finalByDominance " << finalByDominance << "\n";
    finalByDominance->dump(os, 1);
    os << "+++ finalByDominance\n";
  }
  if (parent)
  {
    os << "parent " << parent << " " << parent->proofDisProof;
    os << " " << parent->filter;
    if (parent->bestMove)
      os << " " << parent->bestMove->move << " " << parent->bestMove->record
	 << parent->bestMove->flags;
    if (parent->finalByDominance)
      os << " f " << finalByDominance;
    if (parent->proofSimulation)
      os << " ps " << parent->proofSimulation;
    if (parent->disproofSimulation)
      os << " ds " << parent->disproofSimulation;
    os << "\n";
  }
  printMoves(os, moves);
  printTwins(os, twins);
  if (bestMove)
  {
    os << "depth " << dump_depth << " " << bestMove->record << "\n";
    if ((dump_depth > 0) && (bestMove->record))
      bestMove->record->dump(os, dump_depth-1);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
