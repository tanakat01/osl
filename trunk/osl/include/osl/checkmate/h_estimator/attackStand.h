/* attackStand.h
 */
#ifndef _CHECKMATE_ATTACKSTAND_H
#define _CHECKMATE_ATTACKSTAND_H

#include "osl/pieceStand.h"
#include "osl/move.h"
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
	PieceStand getStandSlow(const State& state, Player pl)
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
	PieceStand getStandAfterMoveSlow(const State& state, Player pl,
					 Move move)
	{
	  PieceStand result = getStandSlow(state, pl);
	  assert(getPlayer(move) == pl);
	  if (isOffBoard(getFrom(move)))
	    result.sub(getPtype(move));
	  else 
	  {
	    const Ptype captured = getCapturePtype(move);
	    result.add(captured);
	  }
	  return result;
	}
      };

      /**
       * double を予想する Estimator の出力を [1,1024] の範囲におさめる
       */
      template <class Estimator>
      struct Truncate
      {
	unsigned int truncate(double val)
	{
	  return std::min(1024u, static_cast<unsigned int>(std::max(1.0, val)));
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
	static void attackH(Player attacker, const State&, Move move, 
			    double& proofNumber, 
			    double& disProofNumber)
	{
	  PieceStand stand = StandWeight::getStandAfterMoveSlow(state, attacker);
	  proofNumber = proofWeights.eval(stand);
	  disProofNumber = disproofWeights.eval(stand);
	}
      
	template <class State>
	static void defenseH(Player attacker, const State&, Move move, 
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
