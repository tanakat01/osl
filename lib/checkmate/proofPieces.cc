/* proofPieces.cc
 */
#include "osl/checkmate/proofPieces.h"
#include "osl/checkmate/checkMoveList.h"
#include "osl/checkmate/checkHashRecord.h"

const osl::PieceStand osl::checkmate::
ProofPieces::defense(const CheckMoveList& moves, const SimpleState& state,
		     PieceStand max)
{
  CheckMoveList::const_iterator p=moves.begin();
  assert(p != moves.end());
  assert(p->record);
  PieceStand result = p->record->proofPieces();
  ++p;
  for (; p!=moves.end(); ++p)
  {
    assert(p->record);
    result = result.max(p->record->proofPieces());
  }
  ProofPiecesUtil::addMonopolizedPieces(state, alt(state.getTurn()), max,
					result);
  return result;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
