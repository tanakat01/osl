/* discriminant.h
 */
#ifndef _CHECKMATE_DISCRIMINANT_H
#define _CHECKMATE_DISCRIMINANT_H

#include "osl/checkmate/h_estimator/attackStand.h"

namespace osl
{
  namespace checkmate
  {
    // TODO: h_estimator のものとクラス整理
    namespace discriminant
    {
      struct AttackStand
      {
	typedef h_estimator::StandWeight weight_t;
	static weight_t weights;
	template <class State>
	static double attackH(Player attacker, const State& state, Move move)
	{
	  const PieceStand stand
	    = weight_t::getStandAfterMoveSlow(state, attacker, move);
	  return weights.eval(stand);
	}
	template <class State>
	static double defenseH(Player attacker, const State& state, Move move)
	{
	  const PieceStand stand = weight_t::getStandSlow(state, attacker);
	  return weights.eval(stand);
	}
	static void readText(std::istream& is)
	{
	  weights.readText(is);
	}
      };

      /**
       * Intercept.
       * 定数を加える．型毎に一つでは辛いのでインスタンスを作りたいところ
       */
      template <class Discriminant>
      struct Intercept
      {
	static double intercept;
	template <class State>
	static double attackH(Player attacker, const State& state, Move move)
	{
	  return Discriminant::attackH(attacker, state, move) + intercept;
	}
      
	template <class State>
	static double defenseH(Player attacker, const State& state, Move move)
	{
	  return Discriminant::defenseH(attacker, state, move) + intercept;
	}
      };
      template <class Discriminant>
      double Intercept<Discriminant>::intercept = 0.0;
      
      template <class Discriminant>
      struct MapDiscriminant
      {
	static unsigned int truncate;
	static void mapDisciriminant(double d, 
				     unsigned int& proofNumber, 
				     unsigned int& disProofNumber)
	{
	  if (d > 0) 
	  {
	    // std::max(truncate, static_cast<unsigned int>(1/d));;
	    proofNumber = 1;
	    disProofNumber = static_cast<unsigned int>(128*d);
	  }
	  else if (d < 0)
	  {
	    // std::max(truncate, static_cast<unsigned int>(1/-d));
	    proofNumber = static_cast<unsigned int>(128*d);
	    disProofNumber = 1;
	  }
	  else
	  {
	    proofNumber = 1;
	    disProofNumber = 1;
	  }
	}
	
	template <class State>
	static void attackH(Player attacker, const State& s, Move move, 
			    unsigned int& proofNumber, 
			    unsigned int& disProofNumber)
	{
	  const double discriminant = Discriminant::attackH(attacker, s, move);
	  mapDisciriminant(discriminant, proofNumber, disProofNumber);
	}
	template <class State>
	static void defenseH(Player attacker, const State& s, Move move, 
			     unsigned int& proofNumber, 
			     unsigned int& disProofNumber)
	{
	  const double discriminant = Discriminant::defenseH(attacker, s, move);
	  mapDisciriminant(discriminant, proofNumber, disProofNumber);
	}
      };
      template <class Discriminant>
      unsigned int MapDiscriminant<Discriminant>::truncate = 1024;
      
    } // namespace discriminant
  } // namespace checkmate
} // namespace osl


#endif /* _CHECKMATE_DISCRIMINANT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
