#include "osl/trace.h"
OSL_TRACE;

/* checkmateSearcher.cc
 */

#include "osl/checkmate/checkmateSearcher.h"
#include "osl/checkmate/checkmateSearcher.tcc"
#include "osl/checkmate/dominanceTable.h"
#include "osl/hashEffectState.h"

namespace osl
{
  namespace checkmate
  {
    template class CheckmateSearcher<HashEffectState,DominanceTable>;
#ifdef __APPLE__
    template ProofDisproof 
    CheckmateSearcher<HashEffectState, DominanceTable, LibertyEstimator, PieceCost>::hasEscapeMove<BLACK>(HashEffectState&, PathEncoding const&, unsigned long, Move);
    template ProofDisproof 
    CheckmateSearcher<HashEffectState, DominanceTable, LibertyEstimator, PieceCost>::hasEscapeMove<WHITE>(HashEffectState&, PathEncoding const&, unsigned long, Move);
    template osl::checkmate::ProofDisproof osl::checkmate::CheckmateSearcher<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::DominanceTable, osl::checkmate::LibertyEstimator, osl::checkmate::PieceCost>::hasCheckmateMove<(osl::Player)0>(osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >&, osl::PathEncoding const&, unsigned long, osl::Move&);
    template osl::checkmate::ProofDisproof osl::checkmate::CheckmateSearcher<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::DominanceTable, osl::checkmate::LibertyEstimator, osl::checkmate::PieceCost>::hasCheckmateMove<(osl::Player)-1>(osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >&, osl::PathEncoding const&, unsigned long, osl::Move&);
#endif
  }
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
