/* oracleDisprover.cc
 */
#include "osl/checkmate/oracleDisprover.h"
#include "osl/checkmate/oracleDisprover.tcc"
#include "osl/checkmate/simpleCheckHashTable.h"
#include "osl/checkmate/dominanceTable.h"
#include "osl/hashEffectState.h"

namespace osl
{
  namespace checkmate
  {
    // explicit template instantiation
    template OracleDisprover<HashEffectState,SimpleCheckHashTable>;
    template OracleDisprover<HashEffectState,DominanceTable>;
  }
}

template <class State, class Table>
bool osl::checkmate::OracleDisprover<State,Table>::
proofNoCheckmateSlow(State& state, DisproofOracleAttack oracle, int distance)
{
  if (attacker == BLACK)
    return proofNoCheckmate<BLACK>(state, oracle, distance);
  else
    return proofNoCheckmate<WHITE>(state, oracle, distance);
}

template <class State, class Table>
bool osl::checkmate::OracleDisprover<State,Table>::
proofEscapeSlow(State& state, DisproofOracleDefense oracle,
		Move& bestMove, Move lastMove, int distance)
{
  if (attacker == BLACK)
    return proofEscape<BLACK>(state, oracle, bestMove, lastMove, distance);
  else
    return proofEscape<WHITE>(state, oracle, bestMove, lastMove, distance);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
