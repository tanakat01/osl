#include "osl/trace.h"
OSL_TRACE;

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
    template class OracleProver<HashEffectState,SimpleCheckHashTable>;
    template class OracleProver<HashEffectState,DominanceTable>;
#ifdef __APPLE__
    template bool OracleProver<HashEffectState, DominanceTable>::
    proofWin<BLACK>(HashEffectState&, PathEncoding const&, ProofOracleAttack<BLACK>, Move&);
    template bool OracleProver<HashEffectState, DominanceTable>::
    proofWin<WHITE>(HashEffectState&, PathEncoding const&, ProofOracleAttack<WHITE>, Move&);
    template bool OracleProver<HashEffectState, DominanceTable>::proofLose<BLACK>(HashEffectState&, PathEncoding const&, ProofOracleDefense<BLACK>, Move);
    template bool OracleProver<HashEffectState, DominanceTable>::proofLose<WHITE>(HashEffectState&, PathEncoding const&, ProofOracleDefense<WHITE>, Move);
    template bool osl::checkmate::OracleProver<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::SimpleCheckHashTable>::proofWin<(osl::Player)0>(osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >&, osl::PathEncoding const&, osl::checkmate::ProofOracleAttack<(osl::Player)0>, osl::Move&);
    template bool osl::checkmate::OracleProver<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::SimpleCheckHashTable>::proofWin<(osl::Player)-1>(osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >&, osl::PathEncoding const&, osl::checkmate::ProofOracleAttack<(osl::Player)-1>, osl::Move&);
    template bool osl::checkmate::OracleProver<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::SimpleCheckHashTable>::proofLose<(osl::Player)0>(osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >&, osl::PathEncoding const&, osl::checkmate::ProofOracleDefense<(osl::Player)0>, osl::Move);
    template bool osl::checkmate::OracleProver<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::SimpleCheckHashTable>::proofLose<(osl::Player)-1>(osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >&, osl::PathEncoding const&, osl::checkmate::ProofOracleDefense<(osl::Player)-1>, osl::Move);
#endif
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
