/* attackStand.h
 */
#ifndef _CHECKMATE_ATTACKSTAND_H
#define _CHECKMATE_ATTACKSTAND_H

#include "osl/pieceStand.h"
#include "osl/move.h"
#include <iosfwd>
namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      struct StandWeight
      {
	double weights[PTYPE_MAX];
	StandWeight();
	void readText(std::istream&);
	double value(Ptype ptype, PieceStand stand)
	{
	  assert(isBasic(ptype));
	  return weights[ptype] * stand.get(ptype);
	}
	double eval(PieceStand stand)
	{
	  double result = 0;
	  result += value(GOLD, stand);
	  result += value(PAWN, stand);
	  result += value(LANCE, stand);
	  result += value(KNIGHT, stand);
	  result += value(SILVER, stand);
	  result += value(BISHOP, stand);
	  result += value(ROOK, stand);
	  return result;
	}
	template <class State>
	static PieceStand getStandSlow(const State& state, Player pl)
	{
	  PieceStand result;
	  for (int num=0; num<PIECE_SIZE; num++)
	  {
	    if (state.getOffBoardMask(pl).isSet(num))
	    {
	      result.add(numTable.getPtype(num));
	    }
	  }
	  return result;
	}
	template <class State>
	static PieceStand getStandAfterMoveSlow(const State& state, Player pl,
						Move move)
	{
	  PieceStand result = getStandSlow(state, pl);
	  assert(getPlayer(move) == pl);
	  if (isOffBoard(getFrom(move)))
	    result.sub(getPtype(move));
	  else 
	  {
	    const Ptype captured = getCapturePtype(move);
	    if (captured != PTYPE_EMPTY)
	      result.add(unpromote(captured));
	  }
	  return result;
	}
      };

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
    
      /**
       * 攻方の持駒による予想.
       * TODO: 持駒はstateと一緒にincremental に更新するほうが速いだろう．
       */
      struct AttackStand
      {
	static StandWeight proofWeights, disproofWeights;
	template <class State>
	static void attackH(Player attacker, const State& state, Move move, 
			    double& proofNumber, 
			    double& disProofNumber)
	{
	  PieceStand stand 
	    = StandWeight::getStandAfterMoveSlow(state, attacker, move);
	  proofNumber = proofWeights.eval(stand);
	  disProofNumber = disproofWeights.eval(stand);
	}
      
	template <class State>
	static void defenseH(Player attacker, const State& state, Move move, 
			     double& proofNumber, 
			     double& disProofNumber)
	{
	  PieceStand stand = StandWeight::getStandSlow(state, attacker);
	  proofNumber = proofWeights.eval(stand);
	  disProofNumber = disproofWeights.eval(stand);
	}
      };
    }
  } // namespace checkmate
} // namespace osl

#endif /* _CHECKMATE_ATTACKSTAND_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
