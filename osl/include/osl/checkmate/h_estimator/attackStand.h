/* attackStand.h
 */
#ifndef _CHECKMATE_ATTACKSTAND_H
#define _CHECKMATE_ATTACKSTAND_H

#include "osl/checkmate/h_estimator/functions.h"
#include "osl/pieceStand.h"
#include "osl/move.h"
#include "osl/carray.h"
#include <iosfwd>
namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      /**
       * 持駒の枚数に対する重み.
       */
      struct StandWeightCommons
      {
	CArray<double, PTYPE_MAX+1> weights;
	void readText(std::istream&);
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
      protected:
	StandWeightCommons(); // no direct instantiation
      };
      

      /**
       * 持駒の枚数に対する重み.
       */
      struct StandWeight : public StandWeightCommons
      {
	StandWeight();
	double value(Ptype ptype, PieceStand stand) const
	{
	  assert(isBasic(ptype));
	  return weights[ptype] * stand.get(ptype);
	}
	double eval(PieceStand stand) const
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
      };
      /**
       * 有無のみを評価
       */
      struct StandBinaryWeight : public StandWeightCommons
      {
	StandBinaryWeight();
	double value(Ptype ptype, PieceStand stand)
	{
	  assert(isBasic(ptype));
	  return stand.get(ptype) ? weights[ptype] : 0.0;
	}
	double eval(PieceStand stand)
	{
	  double result = 0.0;
	  result += value(GOLD, stand);
	  result += value(PAWN, stand);
	  result += value(LANCE, stand);
	  result += value(KNIGHT, stand);
	  result += value(SILVER, stand);
	  result += value(BISHOP, stand);
	  result += value(ROOK, stand);
	  return result;
	}
      };

      /**
       * 攻方の持駒による予想用template.
       * AttackStand と AttackStandFirstPieceImportance の共通部分.
       * TODO: 持駒はstateと一緒にincremental に更新するほうが速いだろう．
       */
      template <class Weight>
      struct StandEval
      {
	static Weight proofWeights, disproofWeights;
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
	static void readProof(std::istream& is)
	{
	  proofWeights.readText(is);
	}
	static void readDisproof(std::istream& is)
	{
	  disproofWeights.readText(is);
	}
      };
      template <class Weight> Weight StandEval<Weight>::proofWeights;
      template <class Weight> Weight StandEval<Weight>::disproofWeights;

      /**
       * 攻方の持駒の枚数による予想.
       */
      typedef StandEval<StandWeight> AttackStand;

      /**
       * 攻方の持駒の有無による予想.
       */
      typedef StandEval<StandBinaryWeight> AttackBinaryStand;

      /**
       * 攻方の持駒の枚数とあるかないかを重視した予想.
       */
      typedef Sum<AttackBinaryStand, AttackStand> 
      AttackStandFirstPieceImportance;
    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl

#endif /* _CHECKMATE_ATTACKSTAND_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
