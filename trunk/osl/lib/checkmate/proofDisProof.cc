#include "osl/checkmate/proofDisProof.h"
#include <boost/static_assert.hpp>
#include <iostream>

namespace osl
{
  namespace checkmate
  {
    BOOST_STATIC_ASSERT(BigProofNumber > PAWN_CHECK_MATE_PROOF);
    BOOST_STATIC_ASSERT(NO_CHECK_MATE_PROOF > PAWN_CHECK_MATE_PROOF);

  } // namespace checkmate
} // namespace osl

std::ostream& osl::checkmate::
operator<<(std::ostream& os, const ProofDisProof& pdp)
{
  switch (pdp)
  {
  case CheckMate:
    os << "CheckMate";
    break;
  case NoEscape:
    os << "NoEscape";
    break;
  case NoCheckMate:
    os << "NoCheckMate";
    break;
  case PawnCheckMate:
    os << "PawnCheckMate";
    break;
  case LoopDetection:
    os << "LoopDetection";
    break;
  default:
    os << "(pdp " << getProof(pdp) << ", " << getDisProof(pdp) << ")";
  }
  return os;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
