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
    template <Player Attacker>
    struct ProofOracleDefense;
  
    /**
     * 詰む類似局面 (攻方).
     * OracleProver が使用
     */
    template <Player Attacker>
    struct ProofOracleAttack
    {
      const CheckHashRecord *guide;
      explicit ProofOracleAttack(const CheckHashRecord *g=0) : guide(g)
      {
	check_assert((!guide) 
		     || ((isCheckmateSuccess(guide->proofDisproof())
			  && (guide->hasBestMove() 
			      && getPlayer(guide->getBestMove()->move) == Attacker))
			 || (guide->dump(), 0)));
	// (guide->proofDisproof() == NoEscape)
      }
      Move oracle() 
      {
	check_assert(guide && guide->hasBestMove());
	return guide->getBestMove()->move;
      }
      inline ProofOracleDefense<Attacker> expandOracle();
      bool isValid() const { return guide; }
    };

    /**
     * 詰む類似局面 (受方).
     * OracleProver や CheckmateSearcher が使用
     */
    template <Player Attacker>
    struct ProofOracleDefense
    {
      const CheckHashRecord *guide;
      explicit ProofOracleDefense(const CheckHashRecord *g=0) : guide(g)
      {
	check_assert((!guide) 
		     || (isCheckmateSuccess(guide->proofDisproof())
			 || (g->dump(), 0)));
      }
      
      /** bestMove の後に受方が defense をしたときのoracle */
      ProofOracleAttack<Attacker> expandOracle(Move defense)
      {
	check_assert(guide);
	check_assert(alt(getPlayer(defense)) == Attacker);
	const CheckMoveList& moves 
	  = (guide->finalByDominance() 
	     ? guide->finalByDominance()->moves
	     : guide->moves);
	for (CheckMoveList::const_iterator p=moves.begin();
	     p!=moves.end(); ++p)
	{
	  if (p->move == defense)
	  {
	    check_assert(p->record || (guide->dump(), 0));
	    check_assert(isCheckmateSuccess(p->record->proofDisproof())
			 || (guide->dump(), 0));
	    return ProofOracleAttack<Attacker>(p->record);
	  }
	}
	return ProofOracleAttack<Attacker>(0);
      }
      bool isValid() const { return guide; }
    };

    template <Player Attacker> inline
    ProofOracleDefense<Attacker> ProofOracleAttack<Attacker>::expandOracle()
    {
      check_assert(guide);
      const CheckHashRecord *nextGuide 
	= guide->hasBestMove() ? guide->getBestMove()->record : 0;
      return ProofOracleDefense<Attacker>(nextGuide);
    }
  } // namespace checkmate
} // namespace osl

#endif /* _PROOFORACLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
