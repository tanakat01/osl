/* proofOracle.h
 */
#ifndef _PROOFORACLE_H
#define _PROOFORACLE_H

#include "osl/checkmate/checkHashRecord.h"
#include <cstddef>
#include <cassert>
namespace osl
{
  namespace checkmate
  {
    struct ProofOracleDefense;
  
    /**
     * 詰将棋での類似局面 (攻方)
     * OracleProver や将来的には CheckmateSearcher が使用
     */
    struct ProofOracleAttack
    {
      const CheckHashRecord *guide;
      explicit ProofOracleAttack(const CheckHashRecord *g=0) : guide(g)
      {
	assert((!guide) || isCheckmateSuccess(guide->proofDisProof));
      }
      Move oracle() 
      {
	assert(guide);
	return (guide->hasBestMove() ? guide->bestMove->move : MOVE_INVALID);
      }
      inline ProofOracleDefense expandOracle();
      bool isValid() const { return guide && (! guide->finalByDominance); }
    };

    /**
     * 詰将棋での類似局面 (受方)
     * OracleProver や将来的には CheckmateSearcher が使用
     */
    struct ProofOracleDefense
    {
      const CheckHashRecord *guide;
      explicit ProofOracleDefense(const CheckHashRecord *g=0) : guide(g)
      {
	assert((!guide) || isCheckmateSuccess(guide->proofDisProof));
      }
      
      /** bestMove の後に受方が defense をしたときのoracle */
      ProofOracleAttack expandOracle(Move defense)
      {
	assert(guide);
	for (CheckMoveList::const_iterator p=guide->solvedMoves.begin();
	     p!=guide->solvedMoves.end(); ++p)
	{
	  if (p->move == defense)
	  {
	    if (isCheckmateSuccess(guide->proofDisProof))
	      return ProofOracleAttack(p->record);
	    return ProofOracleAttack(0);
	  }
	}
	return ProofOracleAttack(0);
      }
      bool isValid() const { return guide && (! guide->finalByDominance); }
    };

    inline ProofOracleDefense ProofOracleAttack::expandOracle()
    {
      assert(guide);
      return ProofOracleDefense(guide->bestMove->record);
    }
  } // namespace checkmate
} // namespace osl

#endif /* _PROOFORACLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
