/* discriminant.h
 */
#ifndef _CHECKMATE_DISCRIMINANT_H
#define _CHECKMATE_DISCRIMINANT_H

#include "osl/checkmate/h_estimator/attackStand.h"
#include "osl/checkmate/h_estimator/weightedLiberty.h"
#include "osl/checkmate/h_estimator/kingPosition.h"
#include "osl/checkmate/h_estimator/ptypeO3x3.h"
#include "osl/checkmate/libertyEstimator.h"
#include "osl/carray.h"
#include <cmath>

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
      struct AttackBinaryStand
      {
	typedef h_estimator::StandBinaryWeight weight_t;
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
       * 玉の周りの利きに基づいた予想.
       * TODO: 指手の後の利きを求める高速なルーチンがほしい
       * そうすれば，const_cast が不要に．
       */
      struct WeightedLiberty3x3
      {
	typedef h_estimator::LibertyWeight3x3 LibertyWeight3x3;
	static LibertyWeight3x3 weights;
	enum { SIZE = LibertyWeight3x3::SIZE };
	
	template <class State>
	static double attackH(Player attacker, const State& state, Move move)
	{
	  CArray<bool, SIZE> effect = {0};
	  LibertyWeight3x3::getEffect
	    (attacker, const_cast<State&>(state), move, effect);

	  return weights.eval(effect);
	}
      
	template <class State>
	static double defenseH(Player attacker, const State& state, Move move)
	{
	  CArray<bool, SIZE> effect = {0};
	  LibertyWeight3x3::getEffect
	    (attacker, const_cast<State&>(state), move, effect);

	  return weights.eval(effect);
	}
	static void readText(std::istream& is)
	{
	  weights.readText(is);
	}
      };

      struct KingPosition
      {
	static h_estimator::KingTable weights;
	template <class State>
	static double attackH(Player attacker, const State& state, Move move)
	{
	  const Position kingPosition
	    = state.getKingPosition(alt(attacker));
	  return weights.eval(kingPosition);
	}

	template <class State>
	static double defenseH(Player attacker, const State& state, Move move)
	{
	  const Position kingPosition
	    = (getPtype(move) == KING) 
	    ? getTo(move) 
	    : state.getKingPosition(alt(attacker));
	  return weights.eval(kingPosition);
	}
	static void readText(std::istream& is)
	{
	  weights.readText(is);
	}
      };

      struct PtypeO3x3
      {
	typedef h_estimator::PtypeOTable3x3 PtypeOTable3x3;
	static PtypeOTable3x3 weights;
	template <class State>
	static double attackH(Player attacker, const State& state, Move move)
	{
	  CArray<unsigned int, PtypeOTable3x3::SIZE> count = { 0 };
	  PtypeOTable3x3::getCount(attacker, const_cast<State&>(state), move, count);
	  return weights.eval(count);
	}

	template <class State>
	static double defenseH(Player attacker, const State& state, Move move)
	{
	  CArray<unsigned int, PtypeOTable3x3::SIZE> count = { 0 };
	  PtypeOTable3x3::getCount(attacker, const_cast<State&>(state), move, count);
	  return weights.eval(count);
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

      /**
       */
      template <class Discriminant>
      struct LogInv2Inv
      {
	static double transform(double val)
	{
	  if (fabs(val) < 0.15)
	    return 0;
	  return 1.0/exp(val);
	}
	template <class State>
	static double attackH(Player attacker, const State& state, Move move)
	{
	  return transform(Discriminant::attackH(attacker, state, move));
	}
      
	template <class State>
	static double defenseH(Player attacker, const State& state, Move move)
	{
	  return transform(Discriminant::defenseH(attacker, state, move));
	}
      };

      /**
       * Sum.
       */
      template <class L, class R>
      struct Sum
      {
	template <class State>
	static double attackH(Player attacker, const State& state, Move move)
	{
	  return L::attackH(attacker, state, move) 
	    + R::attackH(attacker, state, move);
	}
      
	template <class State>
	static double defenseH(Player attacker, const State& state, Move move)
	{
	  return L::defenseH(attacker, state, move)
	    + R::defenseH(attacker, state, move);
	}
	static void readText(std::istream& is)
	{
	  L::readText(is);
	  R::readText(is);
	}
      };

      typedef Sum<AttackBinaryStand,AttackStand> AttackStandFirstPieceImportance;
      
      enum LibertyMapMode { NONE=0, MAX, ASSIGN, SUBSTITUTE };
      template <class Discriminant>
      struct MapDiscriminant
      {
	static unsigned int truncate;
	static unsigned int proofRange;
	static unsigned int disproofRange;
	static unsigned int libertyMode;
	
	static void mapDisciriminant(double d, 
				     unsigned int& proofNumber, 
				     unsigned int& disProofNumber)
	{
#if 0
	  proofNumber    = std::max(1,static_cast<int>((d+1)*proofRange));
	  disProofNumber = std::max(1,static_cast<int>((d-1)*-disproofRange));
	  if (d > 0)
	    disProofNumber += std::max(1,static_cast<int>((d+1)*disproofRange));
	  else if (d < 0)
	    proofNumber    += std::max(1,static_cast<int>((d-1)*-proofRange));
#endif
	  if (d > 0) 
	  {
	    // std::max(truncate, static_cast<unsigned int>(1/d));;
	    proofNumber = 1;
	    disProofNumber = 
	      std::max(1u, std::min(truncate,
				   static_cast<unsigned int>(disproofRange*d)));
	  }
	  else if (d < 0)
	  {
	    d = -d;
	    // std::max(truncate, static_cast<unsigned int>(1/d));
	    proofNumber = 
	      std::max(1u, std::min(static_cast<unsigned int>(proofRange*d),
				    truncate));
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
	  if (libertyMode != SUBSTITUTE)
	  {
	    const double discriminant = Discriminant::attackH(attacker, s, move);
	    mapDisciriminant(discriminant, proofNumber, disProofNumber);
	  }
	  
	  if (libertyMode != NONE)
	  {
	    unsigned int p, d;
	    PureLibertyEstimator::attackH(attacker, s, move, p, d);
	    if (libertyMode == SUBSTITUTE)
	    {
	      proofNumber = p;
	      disProofNumber = d;
	    }
	    if (libertyMode == ASSIGN)
	      proofNumber = p;
	    else if (libertyMode == MAX)
	      proofNumber = std::max(proofNumber, p);
	  }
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
      template <class Discriminant>
      unsigned int MapDiscriminant<Discriminant>::proofRange = 32;
      template <class Discriminant>
      unsigned int MapDiscriminant<Discriminant>::disproofRange = 16;
      template <class Discriminant>
      unsigned int MapDiscriminant<Discriminant>::libertyMode = 0;
      
    } // namespace discriminant
  } // namespace checkmate
} // namespace osl


#endif /* _CHECKMATE_DISCRIMINANT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
