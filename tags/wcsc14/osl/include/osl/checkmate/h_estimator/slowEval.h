/* slowEval.h
 */
#ifndef _SLOWEVAL_H
#define _SLOWEVAL_H

#include "osl/hashEffectState.h"
#include <boost/scoped_ptr.hpp>

namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {

      class HEstimator
      {
      public:
	typedef HashEffectState state_t;
	virtual ~HEstimator();
	virtual void attackH(Player attacker, const state_t& s, Move move, 
			     unsigned int& proofNumber, 
			     unsigned int& disProofNumber)=0;
	virtual void defenseH(Player attacker, const state_t& s, Move move, 
			      unsigned int& proofNumber, 
			      unsigned int& disProofNumber)=0;
      };

      /**
       * 普通の評価関数を HEstimator interface に合わせる．
       */
      template <class Estimator>
      class Wrapper : public HEstimator
      {
      public:
	~Wrapper() {}
	void attackH(Player attacker, const state_t& s, Move move, 
		     unsigned int& proofNumber, 
		     unsigned int& disProofNumber)
	{
	  Estimator::attackH(attacker, s, move, proofNumber, disProofNumber);
	}
	void defenseH(Player attacker, const state_t& s, Move move, 
		      unsigned int& proofNumber, 
		      unsigned int& disProofNumber)
	{
	  Estimator::defenseH(attacker, s, move, proofNumber, disProofNumber);
	}
      };

      /**
       * 遅いが，複数の評価関数を切替可能．
       */
      struct SlowEval
      {
	static boost::scoped_ptr<HEstimator> eval;
	
	typedef HashEffectState state_t;
	static void attackH(Player attacker, const state_t& s, Move move, 
			    unsigned int& proofNumber, 
			    unsigned int& disProofNumber)
	{
	  eval->attackH(attacker, s, move, proofNumber, disProofNumber);
	}
	static void defenseH(Player attacker, const state_t& s, Move move, 
			     unsigned int& proofNumber, 
			     unsigned int& disProofNumber)
	{
	  eval->defenseH(attacker, s, move, proofNumber, disProofNumber);
	}
      };
      
    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl


#endif /* _SLOWEVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
