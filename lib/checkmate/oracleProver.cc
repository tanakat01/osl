/* oracleProver.cc
 */
#include "osl/checkmate/oracleProver.h"
#include "osl/checkmate/oracleProver.tcc"
#include "osl/checkmate/simpleCheckHashTable.h"
#include "osl/checkmate/dominanceTable.h"
#include "osl/hashEffectState.h"

namespace osl
{
  namespace checkmate
  {
    // explicit template instantiation
    template OracleProver<HashEffectState,SimpleCheckHashTable>;
    template OracleProver<HashEffectState,DominanceTable>;
  }
}

template <class State, class Table>
bool osl::checkmate::OracleProver<State,Table>::
proofWinSlow(State& state, ProofOracleAttack oracle, 
	     Move& bestMove, int distance)
{
  if (attacker == BLACK)
    return proofWin<BLACK>(state, oracle, bestMove, distance);
  else
    return proofWin<WHITE>(state, oracle, bestMove, distance);
}

template <class State, class Table>
bool osl::checkmate::OracleProver<State,Table>::
proofLoseSlow(State& state, ProofOracleDefense oracle,
	      Move lastMove, int distance)
{
  if (attacker == BLACK)
    return proofLose<BLACK>(state, oracle, lastMove, distance);
  else
    return proofLose<WHITE>(state, oracle, lastMove, distance);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
