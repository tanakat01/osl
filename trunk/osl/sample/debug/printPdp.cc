/* printPdp.cc
 */
#include "osl/proofDisProof.h"
#include <iostream>

using namespace osl;
int main()
{
  std::cout << "CheckMate " << CheckMate << "\n";
  std::cout << "NoEscape " << NoEscape << "\n";
  std::cout << "NoCheckMate " << NoCheckMate << "\n";
  std::cout << "PawnCheckMate " << PawnCheckMate << "\n";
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
