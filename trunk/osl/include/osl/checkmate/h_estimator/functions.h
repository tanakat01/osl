/* functions.h
 */
#ifndef _CHECKMATE_FUNCTIONS_H
#define _CHECKMATE_FUNCTIONS_H

#include "osl/move.h"
namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      /**
       * Intercept.
       * 定数を加える．インスタンスを作りたいところ
       */
      template <class Estimator>
      struct Intercept
      {
	static double proof, disproof;
	template <class State>
	static void attackH(Player attacker, const State& state, Move move, 
			    double& proofNumber, double& disProofNumber)
	{
	  Estimator::attackH(attacker, state, move, proofNumber, disProofNumber);
	  proofNumber += proof;
	  disProofNumber += disproof;
	}
      
	template <class State>
	static void defenseH(Player attacker, const State& state, Move move, 
			     double& proofNumber, double& disProofNumber)
	{
	  Estimator::defenseH(attacker, state, move, proofNumber, disProofNumber);
	  proofNumber += proof;
	  disProofNumber += disproof;
	}
      };
      template <class Estimator>
      double Intercept<Estimator>::proof;
      template <class Estimator>
      double Intercept<Estimator>::disproof;

      template <class Estimator, unsigned int MaxEstimation=1024>
      struct Inverse
      {
	template <class State>
	static void attackH(Player attacker, const State& state, Move move, 
			    double& proofNumber, double& disProofNumber)
	{
	  Estimator::attackH(attacker, state, move, proofNumber, disProofNumber);
	  proofNumber = 1.0/std::max(1.0/MaxEstimation, proofNumber);
	  disProofNumber = 1.0/std::max(1.0/MaxEstimation, disProofNumber);
	}
      
	template <class State>
	static void defenseH(Player attacker, const State& state, Move move, 
			     double& proofNumber, double& disProofNumber)
	{
	  Estimator::defenseH(attacker, state, move, proofNumber, disProofNumber);
	  proofNumber = 1.0/std::max(1.0/MaxEstimation, proofNumber);
	  disProofNumber = 1.0/std::max(1.0/MaxEstimation, disProofNumber);
	}
      };

      template <class Estimator>
      struct Pow2
      {
	template <class State>
	static void attackH(Player attacker, const State& state, Move move, 
			    double& proofNumber, double& disProofNumber)
	{
	  Estimator::attackH(attacker, state, move, proofNumber, disProofNumber);
	  proofNumber = pow(2.0, proofNumber);
	  disProofNumber = pow(2.0, disProofNumber);
	}
      
	template <class State>
	static void defenseH(Player attacker, const State& state, Move move, 
			     double& proofNumber, double& disProofNumber)
	{
	  Estimator::defenseH(attacker, state, move, proofNumber, disProofNumber);
	  proofNumber = pow(2.0, proofNumber);
	  disProofNumber = pow(2.0, disProofNumber);
	}
      };
      
      /**
       * double を予想する Estimator の出力を [1,1024] の範囲におさめる
       */
      template <class Estimator, unsigned int MaxEstimation=1024>
      struct Truncate
      {
	static unsigned int truncate(double val)
	{
	  return std::min(MaxEstimation, 
			  static_cast<unsigned int>(std::max(1.0, val)));
	}
	template <class State>
	static void attackH(Player attacker, const State& s, Move move, 
			    unsigned int& proofNumber, 
			    unsigned int& disProofNumber)
	{
	  double p, d;
	  Estimator::attackH(attacker, s, move, p, d);
	  proofNumber = truncate(p);
	  disProofNumber = truncate(d);
	}
	template <class State>
	static void defenseH(Player attacker, const State& s, Move move, 
			     unsigned int& proofNumber, 
			     unsigned int& disProofNumber)
	{
	  double p, d;
	  Estimator::defenseH(attacker, s, move, p, d);
	  proofNumber = truncate(p);
	  disProofNumber = truncate(d);
	}
      };
    
    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl

#endif /* _CHECKMATE_FUNCTIONS_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
