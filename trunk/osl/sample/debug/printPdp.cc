/* printPdp.cc
 */
#include "osl/checkmate/proofDisproof.h"
#include <iostream>

using namespace osl;
using namespace osl::checkmate;
int main()
{
  std::cout << "Checkmate "     << (long)Checkmate << "\n";
  std::cout << "NoEscape "      << (long)NoEscape << "\n";
  std::cout << "ProofLimit "    << (long)PROOF_LIMIT << "\n";
  std::cout << "NoCheckmate "   << (long)NoCheckmate << "\n";
  std::cout << "LoopDetection " << (long)LoopDetection << "\n";
  std::cout << "PawnCheckmate " << (long)PawnCheckmate << "\n";
  std::cout << "DisproofLimit " << (long)DISPROOF_LIMIT << "\n";
  unsigned long long pdp;
  while (std::cin >> pdp)
  {
    std::cout << (ProofDisproof)pdp << "\n";
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
