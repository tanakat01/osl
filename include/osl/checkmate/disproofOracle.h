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
      PathEncoding path;
      DisproofOracleDefense(const CheckHashRecord *g, const PathEncoding& p)
	: guide(g), path(p)
      {
	check_assert((!guide) 
		     ||(isCheckmateFail(guide->proofDisProof)
			&& guide->hasBestMove() 
			&& (getPlayer(guide->getBestMove()->move)==alt(Attacker)))
		     || (guide->isLoopDetection(path))
		     || (guide->isVisited)
		     || (guide->proofDisProof == NoEscape)
		     || (guide->dump(), 0));
      }
      Move oracle() 
      {
	check_assert(guide && guide->hasBestMove());
	return guide->getBestMove()->move;
      }
      /**
       * expandOracle する前に，guind->bestMove() の record を確保して
       * isVisited でないかなどを確認すること
       */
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
	check_assert((!guide) 
		     || isCheckmateFail(guide->proofDisProof)
		     || guide->isVisited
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
	    check_assert(p->record
			 || (std::cerr << "oops " << p->move, guide->dump(), 0));
	    const ProofDisProof& pdp = p->record->proofDisProof;
	    if (((! isFinal(pdp)) && (! p->isLoopDetection(path)))
		|| p->record->finalByLoopToDominance)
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
      check_assert(guide);
      const CheckHashRecord *nextGuide = 0;
      // NoEscape ははじきたい． 他の条件は?
      TwinList::const_iterator p = guide->twins.find(path);
      PathEncoding newPath = path;
      if (p != guide->twins.end()) // LoopDetection
      {
	nextGuide = p->move.record;
	check_assert(nextGuide);
	newPath.pushMove(p->move.move);
      }
      if (guide->hasBestMove() 
	  && guide->getBestMove()->record 
	  && isCheckmateFail(guide->getBestMove()->record->proofDisProof))
      {
	nextGuide = guide->getBestMove()->record;
	newPath.pushMove(guide->getBestMove()->move);
      }
      return DisproofOracleAttack<Attacker>(nextGuide, newPath);
    }
  } // namespace checkmate
} // namespace osl

#endif /* _DISPROOFORACLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
