/* disproofOracle.h
 */
#ifndef _DISPROOFORACLE_H
#define _DISPROOFORACLE_H

#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/checkAssert.h"

#include <iostream>
#include <cstddef>
namespace osl
{
  namespace checkmate
  {
    struct DisproofOracleAttack;
  
    /**
     * 詰まない類似局面 (受方).
     * OracleDisrover が使用
     */
    struct DisproofOracleDefense
    {
      const CheckHashRecord *guide;
      explicit DisproofOracleDefense(const CheckHashRecord *g=0) : guide(g)
      {
	check_assert((!guide) 
		     ||(isCheckmateFail(guide->proofDisProof)
			&& guide->hasBestMove())
		     || (guide->isVisited)
		     || (guide->proofDisProof == NoEscape)
		     || (guide->proofDisProof == LoopDetection)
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
      inline DisproofOracleAttack expandOracle();
      bool isValid() const { return guide; }
    };

    /**
     * 詰まない類似局面 (攻方).
     * OracleDisprover が使用
     */
    struct DisproofOracleAttack
    {
      const CheckHashRecord *guide;
      explicit DisproofOracleAttack(const CheckHashRecord *g=0) : guide(g)
      {
	check_assert((!guide) 
		     || (isCheckmateFail(guide->proofDisProof)
		     || (guide->isVisited)
			 || (g->dump(), 0)));
      }
      
      /** 攻方が attack をしたときのoracle */
      DisproofOracleDefense expandOracle(Move attack)
      {
	check_assert(guide);
	check_assert(isCheckmateFail(guide->proofDisProof));
	const CheckMoveList& moves 
	  = (guide->finalByDominance 
	     ? guide->finalByDominance->moves
	     : guide->moves);
	for (CheckMoveList::const_iterator p=moves.begin();
	     p!=moves.end(); ++p)
	{
	  if (p->move == attack)
	  {
	    const ProofDisProof& pdp = p->record->proofDisProof;
	    check_assert(p->record || (std::cerr << "oops " << p->move, guide->dump(), 0));
	    check_assert((isCheckmateFail(pdp)
			  && p->record->hasBestMove())
			 || (p->record->proofDisProof == NoEscape)
			 || (guide->proofDisProof == LoopDetection)
			 || (std::cerr << "oops " << p->move, guide->dump(), 0));
	    return DisproofOracleDefense(isCheckmateFail(pdp) ? p->record : 0);
	  }
	}
	return DisproofOracleDefense(0);
      }
      bool isValid() const { return guide; }
    };

    inline DisproofOracleAttack DisproofOracleDefense::expandOracle()
    {
      check_assert(guide);
      const CheckHashRecord *nextGuide = 0;
      if (guide->hasBestMove() 
	  && guide->getBestMove()->record 
	  && isCheckmateFail(guide->getBestMove()->record->proofDisProof))
	nextGuide = guide->getBestMove()->record;
      return DisproofOracleAttack(nextGuide);
    }
  } // namespace checkmate
} // namespace osl

#endif /* _DISPROOFORACLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
