#include "osl/misc/ncores.h"

#include <iostream>

int main(int /*argc*/, char ** /*argv*/)
{
  std::cout << "Cores: " << osl::misc::ncores() << std::endl;

  return 0;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
