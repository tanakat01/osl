/* disproofOracle.h
 */
#ifndef _DISPROOFORACLE_H
#define _DISPROOFORACLE_H

#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/checkAssert.h"
#include "osl/pathEncoding.h"

#include <iostream>
#include <cstddef>
namespace osl
{
  namespace checkmate
  {
    template <Player Attacker>
    struct DisproofOracleAttack;
  
    /**
     * 詰まない類似局面 (受方).
     * OracleDisrover が使用
     */
    template <Player Attacker>
    struct DisproofOracleDefense
    {
      const CheckHashRecord *guide;
      const CheckHashRecord *nextGuide;
      PathEncoding path;
      Move bestMove;
      DisproofOracleDefense(CheckHashRecord *g, const PathEncoding& p)
	: guide(g), nextGuide(0), path(p), bestMove(MOVE_INVALID)
      {
	if (guide)
	{
	  if (guide->hasBestMove() 
	      && guide->getBestMove()->record 
	      && isCheckmateFail(guide->getBestMove()->record->proofDisProof))
	  {
	    nextGuide = guide->getBestMove()->record;
	    bestMove = guide->getBestMove()->move;
	    if (! isCheckmateFail(guide->proofDisProof))
	      g->proofDisProof =
		guide->getBestMove()->record->proofDisProof;
	  }
	  else
	  {
	    TwinList::const_iterator p = guide->twins.find(path);
	    if (p != guide->twins.end()) // LoopDetection
	    {
	      nextGuide = p->move.record;
	      bestMove = p->move.move;
	    }
	  }
	  check_assert((isCheckmateFail(guide->proofDisProof)
			&& guide->hasBestMove() 
			&& (getPlayer(guide->getBestMove()->move)==alt(Attacker)))
		       || (guide->isLoopDetection(path))
		       || (guide->proofDisProof == NoEscape)
		       || (guide->dump(), 0));
	}
      }
      DisproofOracleDefense(CheckHashRecord *g)
	: guide(g), nextGuide(0), path(alt(Attacker)), bestMove(MOVE_INVALID)
      {
	if (guide)
	{
	  if (guide->hasBestMove() 
	      && guide->getBestMove()->record 
	      && isCheckmateFail(guide->getBestMove()->record->proofDisProof))
	  {
	    nextGuide = guide->getBestMove()->record;
	    bestMove = guide->getBestMove()->move;
	    if (! isCheckmateFail(guide->proofDisProof))
	      g->proofDisProof =
		guide->getBestMove()->record->proofDisProof;
	  }
	  else if (! guide->twins.empty())
	  {
	    for (TwinList::const_iterator p=guide->twins.begin();
		 p!=guide->twins.end(); ++p)
	    {
	      path = p->path;
	      bestMove = p->move.move;
	      nextGuide = p->move.record;
	      if (nextGuide)
		break;
	    }
	  }
	  check_assert((guide->hasBestMove() 
			&& isCheckmateFail(guide->getBestMove()->record->proofDisProof)
			&& (getPlayer(guide->getBestMove()->move)==alt(Attacker)))
		       || (guide->isLoopDetection(path))
		       || (guide->proofDisProof == NoEscape)
		       || (guide->dump(), 0));
	}
      }
      Move oracle() 
      {
	check_assert(guide && nextGuide);
	return bestMove;
      }
      inline DisproofOracleAttack<Attacker> expandOracle() const;
      bool isValid() const { return guide; }
    };

    /**
     * 詰まない類似局面 (攻方).
     * OracleDisprover が使用
     */
    template <Player Attacker>
    struct DisproofOracleAttack
    {
      const CheckHashRecord *guide;
      PathEncoding path;
      DisproofOracleAttack(const CheckHashRecord *g, const PathEncoding& p)
	: guide(g), path(p)
      {
	if (guide && 
	    (! (isCheckmateFail(guide->proofDisProof)
		|| guide->isLoopDetection(path))))
	{
	  // TODO: ここに来るのは LoopDetection に失敗した時だけなので
	  // 事前に効率的に判定したい
	  guide = 0;
	}
	check_assert((!guide) 
		     || isCheckmateFail(guide->proofDisProof)
		     || guide->isLoopDetection(path)
		     || (g->dump(), 0));
      }
      DisproofOracleAttack(const CheckHashRecord *g)
	: guide(g), path(Attacker)
      {
	if (guide && (! isCheckmateFail(guide->proofDisProof))
	    && (! guide->twins.empty()))
	{
	  path = guide->twins.begin()->path;
	}
	check_assert((!guide) 
		     || isCheckmateFail(guide->proofDisProof)
		     || guide->isLoopDetection(path)
		     || (g->dump(), 0));
      }
      
      /** 攻方が attack をしたときのoracle */
      DisproofOracleDefense<Attacker> expandOracle(Move attack) const
      {
	check_assert(guide);
	check_assert(isCheckmateFail(guide->proofDisProof)
		     || guide->isLoopDetection(path));
	check_assert(getPlayer(attack) == Attacker);
	const CheckMoveList& moves 
	  = (guide->finalByDominance 
	     ? guide->finalByDominance->moves
	     : guide->moves);
	for (CheckMoveList::const_iterator p=moves.begin();
	     p!=moves.end(); ++p)
	{
	  if (p->move == attack)
	  {
	    if (! p->record)
	      break;
	    const ProofDisProof& pdp = p->record->proofDisProof;
	    if ((pdp != NoCheckMate)
		&& (pdp != PawnCheckMate)
		&& (! (guide->bestResultInSolved == PawnCheckMate
		       && (pdp == NoEscape)))
		&& (! p->isLoopDetection(path)))
	    {
	      break;
	    }
	    PathEncoding newPath = path;
	    newPath.pushMove(p->move);
	    check_assert(p->record->isLoopDetection(newPath)
			 || (isCheckmateFail(pdp) && p->record->hasBestMove())
			 || (p->record->proofDisProof == NoEscape)
			 || (std::cerr << "oops " << p->move, guide->dump(), 0));
	    return DisproofOracleDefense<Attacker>(p->record, newPath);
	  }
	}
	return DisproofOracleDefense<Attacker>(0,PathEncoding());
      }
      bool isValid() const { return guide; }
    };

    template <Player Attacker>
    inline DisproofOracleAttack<Attacker> 
    DisproofOracleDefense<Attacker>::expandOracle() const
    {
      PathEncoding newPath = path;
      newPath.pushMove(bestMove);
      return DisproofOracleAttack<Attacker>(nextGuide, newPath);
    }
  } // namespace checkmate
} // namespace osl

#endif /* _DISPROOFORACLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
