#include "osl/trace.h"
OSL_TRACE;

/* validMove.cc
 */
#include "osl/search/validMove.h"
#include "osl/move_classifier/pawnDropCheckmate.h"
#include "osl/move_classifier/moveAdaptor.h"

bool osl::search::ValidMove::
isValid(const NumEffectState& state, Move m)
{
  typedef move_classifier::PlayerMoveAdaptor<move_classifier::PawnDropCheckmate>
    PawnDropCheckmate_t;
  return state.isAlmostValidMove<false>(m)
    && (! PawnDropCheckmate_t::isMember(state, m));
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
