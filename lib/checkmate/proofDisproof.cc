#include "osl/trace.h"
OSL_TRACE;

#include "osl/checkmate/proofDisproof.h"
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
operator<<(std::ostream& os, const ProofDisproof& pdp)
{
  switch (pdp)
  {
  case Checkmate:
    os << "Checkmate";
    break;
  case NoEscape:
    os << "NoEscape";
    break;
  case NoCheckmate:
    os << "NoCheckmate";
    break;
  case PawnCheckmate:
    os << "PawnCheckmate";
    break;
  case LoopDetection:
    os << "LoopDetection";
    break;
  default:
    os << "pdp-" << getProof(pdp) << "," << getDisproof(pdp);
  }
  return os;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
