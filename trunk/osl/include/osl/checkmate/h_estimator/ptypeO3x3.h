/* ptypeO3x3.h
 */
#ifndef _PTYPEO3X3_H
#define _PTYPEO3X3_H

#include "osl/move.h"
#include "osl/doUndoMoveLock.h"
#include "osl/carray.h"
#include <iosfwd>
namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {

      struct PtypeOTable3x3
      {
	enum { SIZE = PTYPEO_MAX-PTYPEO_MIN + 1 };
	CArray<double, SIZE> weights;
	PtypeOTable3x3();
	double value(const CArray<unsigned int, SIZE>& counts,
		     PtypeO ptypeo) const
	{
	  return counts[ptypeo-PTYPEO_MIN]*weights[ptypeo-PTYPEO_MIN];
	}
	double eval(const CArray<unsigned int, SIZE>& counts) const
	{
	  double result = 0;
	  result += value(counts, NEW_PTYPEO(BLACK,PPAWN));
	  result += value(counts, NEW_PTYPEO(BLACK,PLANCE));
	  result += value(counts, NEW_PTYPEO(BLACK,PKNIGHT));
	  result += value(counts, NEW_PTYPEO(BLACK,PSILVER));
	  result += value(counts, NEW_PTYPEO(BLACK,PBISHOP));
	  result += value(counts, NEW_PTYPEO(BLACK,PROOK));
	  result += value(counts, NEW_PTYPEO(BLACK,GOLD));
	  result += value(counts, NEW_PTYPEO(BLACK,PAWN));
	  result += value(counts, NEW_PTYPEO(BLACK,LANCE));
	  result += value(counts, NEW_PTYPEO(BLACK,KNIGHT));
	  result += value(counts, NEW_PTYPEO(BLACK,SILVER));
	  result += value(counts, NEW_PTYPEO(BLACK,BISHOP));
	  result += value(counts, NEW_PTYPEO(BLACK,ROOK));
	  result += value(counts, NEW_PTYPEO(WHITE,PPAWN));
	  result += value(counts, NEW_PTYPEO(WHITE,PLANCE));
	  result += value(counts, NEW_PTYPEO(WHITE,PKNIGHT));
	  result += value(counts, NEW_PTYPEO(WHITE,PSILVER));
	  result += value(counts, NEW_PTYPEO(WHITE,PBISHOP));
	  result += value(counts, NEW_PTYPEO(WHITE,PROOK));
	  result += value(counts, NEW_PTYPEO(WHITE,GOLD));
	  result += value(counts, NEW_PTYPEO(WHITE,PAWN));
	  result += value(counts, NEW_PTYPEO(WHITE,LANCE));
	  result += value(counts, NEW_PTYPEO(WHITE,KNIGHT));
	  result += value(counts, NEW_PTYPEO(WHITE,SILVER));
	  result += value(counts, NEW_PTYPEO(WHITE,BISHOP));
	  result += value(counts, NEW_PTYPEO(WHITE,ROOK));
	  return result;
	}
	void readText(std::istream&);

	template <class State>
	static PtypeO get(const State& state, Position base, Direction dir)
	{
	  const Position target = base + directionTable.getOffsetForBlack(dir);
	  return getPtypeO(state.getPieceAt(target));
	}

	/**
	 * TODO: 簡単にdoUndo をはずせる．
	 */
	template <class State>
	static void getCount(Player attacker, State& state, Move move, 
			     CArray<unsigned int, SIZE>& count)
	{
	  DoUndoMoveLock lock(state, move);
	  const Player defender = alt(attacker);
	  const Position pos = state.getKingPosition(defender);
	  count[get(state, pos, UL) - PTYPEO_MIN]++;
	  count[get(state, pos, U)  - PTYPEO_MIN]++;
	  count[get(state, pos, UR) - PTYPEO_MIN]++;
	  count[get(state, pos, L)  - PTYPEO_MIN]++;
	  count[get(state, pos, R)  - PTYPEO_MIN]++;
	  count[get(state, pos, DL) - PTYPEO_MIN]++;
	  count[get(state, pos, D)  - PTYPEO_MIN]++;
	  count[get(state, pos, DR) - PTYPEO_MIN]++;
	}
      };
      
      struct PtypeO3x3
      {
	static PtypeOTable3x3 proofWeights, disproofWeights;
	template <class State>
	static void attackH(Player attacker, const State& state, Move move, 
			    double& proofNumber, double& disProofNumber)
	{
	  CArray<unsigned int, PtypeOTable3x3::SIZE> count = { 0 };
	  PtypeOTable3x3::getCount(attacker, const_cast<State&>(state), move, count);

	  proofNumber    = proofWeights.eval(count);
	  disProofNumber = disproofWeights.eval(count);
	}

	template <class State>
	static void defenseH(Player attacker, const State& state, Move move, 
			     double& proofNumber, double& disProofNumber)
	{
	  CArray<unsigned int, PtypeOTable3x3::SIZE> count = { 0 };
	  PtypeOTable3x3::getCount(attacker, const_cast<State&>(state), move, count);

	  proofNumber    = proofWeights.eval(count);
	  disProofNumber = disproofWeights.eval(count);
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

#endif /* _PTYPEO3X3_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
