/* disproofPieces.cc
 */
#include "osl/checkmate/disproofPieces.h"
#include "osl/checkmate/checkMoveList.h"
#include "osl/checkmate/checkHashRecord.h"

const osl::PieceStand osl::checkmate::
DisproofPieces::attack(const CheckMoveList& moves, const SimpleState& state,
		       const PieceStand max)
{
  // 作りかけ 10/29/2004
  CheckMoveList::const_iterator p=moves.begin();
  assert(p != moves.end());
  assert(p->record);
  PieceStand result; // = p->record->disproofPieces();
  ++p;
  for (; p!=moves.end(); ++p)
  {
    assert(p->record);
    // twin list も見ないと?
    // result = result.max(p->record->disproofPieces());
  }
  ProofPiecesUtil::addMonopolizedPieces(state, alt(state.getTurn()), max, result);
  return result;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
