/* printPdp.cc
 */
#include "osl/checkmate/proofDisProof.h"
#include <iostream>

using namespace osl;
using namespace osl::checkmate;
int main()
{
  std::cout << "CheckMate "     << (long)CheckMate << "\n";
  std::cout << "NoEscape "      << (long)NoEscape << "\n";
  std::cout << "NoCheckMate "   << (long)NoCheckMate << "\n";
  std::cout << "LoopDetection " << (long)LoopDetection << "\n";
  std::cout << "PawnCheckMate " << (long)PawnCheckMate << "\n";
  unsigned long long pdp;
  while (std::cin >> pdp)
  {
    std::cout << (ProofDisProof)pdp << "\n";
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
