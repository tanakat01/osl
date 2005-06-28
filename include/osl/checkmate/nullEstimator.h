/* nullEstimator.h
 */
#ifndef _NULLESTIMATOR_H
#define _NULLESTIMATOR_H

#include "osl/move.h"
namespace osl
{
  namespace checkmate
  {
    /** plain df-pn のためのHの予想 */
    struct NullEstimator
    {
      /** 攻撃側の move に対する proofNumber と disproofNumber を予想する */
      template <class State>
      static void attackH(Player attacker, const State&, Move move, 
			  unsigned int& proofNumber, unsigned int& disproofNumber)
      {
	proofNumber = 1;
	disproofNumber = 1;
      }
      
      /** 防御側の move に対する proofNumber と disproofNumber を予想する */
      template <class State>
      static void defenseH(Player attacker, const State&, Move move, 
			   unsigned int& proofNumber, unsigned int& disproofNumber)
      {
	proofNumber = 1;
	disproofNumber = 1;
      }
    };
  } // namespace checkmate
} // namespace osl

#endif /* _NULLESTIMATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
