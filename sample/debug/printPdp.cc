/* printPdp.cc
 */
#include "osl/proofDisProof.h"
#include <iostream>

using namespace osl;
int main()
{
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
