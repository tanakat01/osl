/* weightedLiberty.h
 */
#ifndef _CHECKMATE_WEIGHTEDLIBERTY_H
#define _CHECKMATE_WEIGHTEDLIBERTY_H

#include "osl/direction.h"
#include "osl/doUndoMoveLock.h"

namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {

      /**
       * 玉の周りの利きに対する重み
       */
      struct LibertyWeight3x3
      {
	enum { SIZE = SHORT_DIRECTION_MAX+1 };
	
	CArray<double, SIZE> weights;
	LibertyWeight3x3();
	void readText(std::istream&);
	double value(const CArray<bool,SIZE>& effect,
		     Direction dir) const
	{
	  return (effect[dir] ? weights[dir] : 0.0);
	}
	double eval(const CArray<bool,SIZE>& effect) const
	{
	  double result = 0.0;
	  result += value(effect, UL);
	  result += value(effect, U);
	  result += value(effect, UR);
	  result += value(effect, L);
	  result += value(effect, R);
	  result += value(effect, DL);
	  result += value(effect, D);
	  result += value(effect, DR);
	  return result;
	}
	template <class State>
	static bool getEffect(const State& state, Player attacker, Player defender,
			      Position kingPosition, Direction dir)
	{
	  const Position target
	    = kingPosition + directionTable.getOffset(defender, dir);
	  return state.hasEffectBy(attacker, target);
	}
	template <class State>
	static void getEffect(Player attacker, State& state, Move move, 
			      CArray<bool, SIZE>&  effect)
	{
	  DoUndoMoveLock lock(state, move);
	  const Player defender = alt(attacker);
	  const Position pos = state.getKingPosition(defender);
	  effect[UL] = getEffect(state, attacker, defender, pos, UL);
	  effect[U]  = getEffect(state, attacker, defender, pos, U);
	  effect[UR] = getEffect(state, attacker, defender, pos, UR);
	  effect[L]  = getEffect(state, attacker, defender, pos, L);
	  effect[R]  = getEffect(state, attacker, defender, pos, R);
	  effect[DL] = getEffect(state, attacker, defender, pos, DL);
	  effect[D]  = getEffect(state, attacker, defender, pos, D);
	  effect[DR] = getEffect(state, attacker, defender, pos, DR);
	}
      };
      
      /**
       * 玉の周りの利きに基づいた予想.
       * TODO: 指手の後の利きを求める高速なルーチンがほしい
       * そうすれば，const_cast が不要に．
       */
      struct WeightedLiberty3x3
      {
	static LibertyWeight3x3 proofWeights, disproofWeights;
	template <class State>
	static void attackH(Player attacker, const State& state, Move move, 
			    double& proofNumber, 
			    double& disProofNumber)
	{
	  CArray<bool, LibertyWeight3x3::SIZE> effect = {0};
	  LibertyWeight3x3::getEffect
	    (attacker, const_cast<State&>(state), move, effect);

	  proofNumber = proofWeights.eval(effect);
	  disProofNumber = disproofWeights.eval(effect);
	}
      
	template <class State>
	static void defenseH(Player attacker, const State& state, Move move, 
			     double& proofNumber, 
			     double& disProofNumber)
	{
	  CArray<bool, LibertyWeight3x3::SIZE> effect = {0};
	  LibertyWeight3x3::getEffect
	    (attacker, const_cast<State&>(state), move, effect);

	  proofNumber = proofWeights.eval(effect);
	  disProofNumber = disproofWeights.eval(effect);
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


#endif /* _CHECKMATE_WEIGHTEDLIBERTY_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
