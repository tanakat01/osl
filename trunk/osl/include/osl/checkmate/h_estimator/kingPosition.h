/* kingPosition.h
 */
#ifndef _CHECKMATE_KINGPOSITION_H
#define _CHECKMATE_KINGPOSITION_H

#include "osl/move.h"
#include "osl/carray.h"
#include <iosfwd>
namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {

      struct KingTable
      {
	CArray<double, POSITION_SIZE> weights;
	KingTable();
	double eval(Position pos) const
	{
	  return weights[pos];
	}
	void readText(std::istream&);
      };
      

      struct KingPosition
      {
	static KingTable proofWeights, disproofWeights;
	template <class State>
	static void attackH(Player attacker, const State& state, Move move, 
			    double& proofNumber, double& disProofNumber)
	{
	  const Position kingPosition
	    = state.getKingPosition(alt(attacker));
	  proofNumber = proofWeights.eval(kingPosition);
	  disProofNumber = disproofWeights.eval(kingPosition);
	}

	template <class State>
	static void defenseH(Player attacker, const State& state, Move move, 
			     double& proofNumber, double& disProofNumber)
	{
	  const Position kingPosition
	    = (getPtype(move) == KING) 
	    ? getTo(move) 
	    : state.getKingPosition(alt(attacker));
	  proofNumber = proofWeights.eval(kingPosition);
	  disProofNumber = disproofWeights.eval(kingPosition);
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


    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl

#endif /* _CHECKMATE_KINGPOSITION_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
