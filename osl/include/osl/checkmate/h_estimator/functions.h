/* functions.h
 */
#ifndef _CHECKMATE_FUNCTIONS_H
#define _CHECKMATE_FUNCTIONS_H

#include "osl/move.h"
#include "osl/checkmate/libertyEstimator.h"
#include <cmath>
#include <iosfwd>
namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      /**
       * 二つの予想の和を作る
       */
      template <class L, class R>
      struct Sum
      {
	template <class State>
	static void attackH(Player attacker, const State& state, Move move, 
			    double& proofNumber, double& disProofNumber)
	{
	  double pl, dl;
	  L::attackH(attacker, state, move, pl, dl);
	  double pr, dr;
	  R::attackH(attacker, state, move, pr, dr);
	  proofNumber    = pl + pr;
	  disProofNumber = dl + dr;
	}
      
	template <class State>
	static void defenseH(Player attacker, const State& state, Move move, 
			     double& proofNumber, double& disProofNumber)
	{
	  double pl, dl;
	  L::defenseH(attacker, state, move, pl, dl);
	  double pr, dr;
	  R::defenseH(attacker, state, move, pr, dr);
	  proofNumber    = pl + pr;
	  disProofNumber = dl + dr;
	}

	static void readProof(std::istream& is)
	{
	  L::readProof(is);
	  R::readProof(is);
	}
	static void readDisproof(std::istream& is)
	{
	  L::readDisproof(is);
	  R::readDisproof(is);
	}
      };
      

      /**
       * Intercept.
       * 定数を加える．型毎に一つでは辛いのでインスタンスを作りたいところ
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
      double Intercept<Estimator>::proof = 0.0;
      template <class Estimator>
      double Intercept<Estimator>::disproof = 0.0;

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
	static unsigned int divide;
	static unsigned int truncate(double val)
	{
	  val /= divide;
	  return std::min(MaxEstimation, 
			  static_cast<unsigned int>(std::max(1.0, val)));
	}
	template <class State>
	static void attackH(Player attacker, const State& s, Move move, 
			    unsigned int& proofNumber, 
			    unsigned int& disProofNumber)
	{
#if 1	  
	  double p, d;
	  Estimator::attackH(attacker, s, move, p, d);
	  proofNumber = truncate(p);
	  disProofNumber = truncate(d);
#endif
#if 0
	  {
	    unsigned int p, d;
	    PureLibertyEstimator::attackH(attacker, s, move, p, d);
	    proofNumber = p;
	    disProofNumber = d;
	  }
#endif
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
      template <class Estimator, unsigned int MaxEstimation>
      unsigned int Truncate<Estimator, MaxEstimation>::divide=1;

      template <class Estimator>
      struct LimitPair
      {
	static unsigned int tolerance;
	template <class State>
	static void attackH(Player attacker, const State& s, Move move, 
			    unsigned int& proofNumber, 
			    unsigned int& disProofNumber)
	{
	  Estimator::attackH(attacker, s, move, proofNumber, disProofNumber);
	  adjust(proofNumber, disProofNumber);
	}
	template <class State>
	static void defenseH(Player attacker, const State& s, Move move, 
			     unsigned int& proofNumber, 
			     unsigned int& disProofNumber)
	{
	  Estimator::defenseH(attacker, s, move, proofNumber, disProofNumber);
	  adjust(proofNumber, disProofNumber);
	}
	static void adjust(unsigned int& proofNumber, unsigned int& disProofNumber)
	{
	  if (proofNumber > disProofNumber*tolerance)
	    proofNumber = disProofNumber*tolerance;
	  else if (disProofNumber > proofNumber*tolerance)
	    disProofNumber = proofNumber*tolerance;
	}
      };
      template <class Estimator> 
      unsigned int LimitPair<Estimator>::tolerance=1024;


      /**
       * unsigned int を予想する Estimator を double を期待する
       * フィルタにつなげる wrapper. 普通は不要
       */
      template <class Estimator>
      struct Unsigned2Double
      {
	template <class State>
	static void attackH(Player attacker, const State& s, Move move, 
			    double& proofNumber, 
			    double& disProofNumber)
	{
	  unsigned int p, d;
	  Estimator::attackH(attacker, s, move, p, d);
	  proofNumber = static_cast<double>(p);
	  disProofNumber = static_cast<double>(d);
	}
	template <class State>
	static void defenseH(Player attacker, const State& s, Move move, 
			     double& proofNumber, 
			     double& disProofNumber)
	{
	  unsigned int p, d;
	  Estimator::defenseH(attacker, s, move, p, d);
	  proofNumber = static_cast<double>(p);
	  disProofNumber = static_cast<double>(d);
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
