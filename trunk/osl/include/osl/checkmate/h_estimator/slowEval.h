/* slowEval.h
 */
#ifndef _SLOWEVAL_H
#define _SLOWEVAL_H

#include "osl/checkmate/h_seed/features.h"
#include "osl/state/numEffectState.h"
#include <boost/scoped_ptr.hpp>

namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      struct LinearWeights
      {
	const double *weights;
	double intercept;
	int max;
	explicit LinearWeights(const double *w=0, double i=0.0, int m=1)
	  : weights(w), intercept(i), max(m)
	{
	}
      };
      
      /**
       * 遅いが，複数の評価関数を切替可能．
       */
      struct SlowEval
      {
	static boost::scoped_ptr<h_seed::Features> eval;
	static LinearWeights attack_proof, attack_disproof;
	static LinearWeights defense_proof, defense_disproof;
	static void init(const char *attack_proof, const char *attack_disproof,
			 const char *defense_proof, const char *defense_disproof);
	
	typedef NumEffectState state_t;
	static void estimate(const LinearWeights& proof, 
			     const LinearWeights& disproof,
			     Player attacker, const state_t& s, Move move, 
			     unsigned int& proof_number, 
			     unsigned int& disproof_number);
	static unsigned int saturate(double v, int max)
	{
	  const int val = static_cast<int>(v);
	  return std::max(1, std::min(val, max));
	}
	static void attackH(Player attacker, const state_t& s, Move move, 
			    unsigned int& proof_number, 
			    unsigned int& disproof_number)
	{
	  return estimate(attack_proof, attack_disproof,
			  attacker, s, move, proof_number, disproof_number);
	}
	static void defenseH(Player attacker, const state_t& s, Move move, 
			     unsigned int& proof_number, 
			     unsigned int& disproof_number)
	{
	  return estimate(defense_proof, defense_disproof,
			  attacker, s, move, proof_number, disproof_number);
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
