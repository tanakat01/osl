/* proofOracle.h
 */
#ifndef _PROOFORACLE_H
#define _PROOFORACLE_H

#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/checkAssert.h"
#include <cstddef>
namespace osl
{
  namespace checkmate
  {
    struct ProofOracleDefense;
  
    /**
     * 詰将棋での類似局面 (攻方).
     * OracleProver や将来的には CheckmateSearcher が使用
     */
    struct ProofOracleAttack
    {
      const CheckHashRecord *guide;
      explicit ProofOracleAttack(const CheckHashRecord *g=0) : guide(g)
      {
	check_assert((!guide) 
		     || ((isCheckmateSuccess(guide->proofDisProof)
			  && ((guide->proofDisProof == NoEscape)
			      || guide->hasBestMove()))
			 || (guide->dump(), 0)));
      }
      Move oracle() 
      {
	check_assert(guide && guide->hasBestMove());
	return guide->getBestMove()->move;
      }
      inline ProofOracleDefense expandOracle();
      bool isValid() const { return guide; }
    };

    /**
     * 詰将棋での類似局面 (受方).
     * OracleProver や将来的には CheckmateSearcher が使用
     */
    struct ProofOracleDefense
    {
      const CheckHashRecord *guide;
      explicit ProofOracleDefense(const CheckHashRecord *g=0) : guide(g)
      {
	check_assert((!guide) 
		     || (isCheckmateSuccess(guide->proofDisProof)
			 || (g->dump(), 0)));
      }
      
      /** bestMove の後に受方が defense をしたときのoracle */
      ProofOracleAttack expandOracle(Move defense)
      {
	check_assert(guide);
	const CheckMoveList& moves 
	  = (guide->finalByDominance 
	     ? guide->finalByDominance->moves
	     : guide->moves);
	for (CheckMoveList::const_iterator p=moves.begin();
	     p!=moves.end(); ++p)
	{
	  if (p->move == defense)
	  {
	    check_assert(p->record || (guide->dump(), 0));
	    check_assert(isCheckmateSuccess(p->record->proofDisProof)
			 || (guide->dump(), 0));
	    return ProofOracleAttack(p->record);
	  }
	}
	return ProofOracleAttack(0);
      }
      bool isValid() const { return guide; }
    };

    inline ProofOracleDefense ProofOracleAttack::expandOracle()
    {
      check_assert(guide);
      const CheckHashRecord *nextGuide 
	= guide->hasBestMove() ? guide->getBestMove()->record : 0;
      return ProofOracleDefense(nextGuide);
    }
  } // namespace checkmate
} // namespace osl

#endif /* _PROOFORACLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
