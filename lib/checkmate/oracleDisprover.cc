#include "osl/trace.h"
OSL_TRACE;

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
    template class OracleDisprover<HashEffectState,SimpleCheckHashTable>;
    template class OracleDisprover<HashEffectState,DominanceTable>;
#ifdef __APPLE__
    template bool OracleDisprover<HashEffectState, DominanceTable>::proofEscape<BLACK>(HashEffectState&, PathEncoding const&, DisproofOracleDefense<BLACK>, Move&, Move);
    template bool OracleDisprover<HashEffectState, DominanceTable>::proofEscape<WHITE>(HashEffectState&, PathEncoding const&, DisproofOracleDefense<WHITE>, Move&, Move);
    template bool OracleDisprover<HashEffectState, DominanceTable>::proofNoCheckmate<BLACK>(HashEffectState&, PathEncoding const&, DisproofOracleAttack<BLACK>);
    template bool OracleDisprover<HashEffectState, DominanceTable>::proofNoCheckmate<WHITE>(HashEffectState&, PathEncoding const&, DisproofOracleAttack<WHITE>);
    template bool osl::checkmate::OracleDisprover<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::SimpleCheckHashTable>::proofEscape<(osl::Player)0>(osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >&, osl::PathEncoding const&, osl::checkmate::DisproofOracleDefense<(osl::Player)0>, osl::Move&, osl::Move);
    template bool osl::checkmate::OracleDisprover<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::SimpleCheckHashTable>::proofEscape<(osl::Player)-1>(osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >&, osl::PathEncoding const&, osl::checkmate::DisproofOracleDefense<(osl::Player)-1>, osl::Move&, osl::Move);
    template bool osl::checkmate::OracleDisprover<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::SimpleCheckHashTable>::proofNoCheckmate<(osl::Player)0>(osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >&, osl::PathEncoding const&, osl::checkmate::DisproofOracleAttack<(osl::Player)0>);
    template bool osl::checkmate::OracleDisprover<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::SimpleCheckHashTable>::proofNoCheckmate<(osl::Player)-1>(osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >&, osl::PathEncoding const&, osl::checkmate::DisproofOracleAttack<(osl::Player)-1>);
#endif
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
