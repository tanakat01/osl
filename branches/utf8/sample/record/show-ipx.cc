/* show-ipx.cc
 */
#include "osl/record/kisen.h"

#include <iostream>
using namespace osl;

int main(int argc, char **argv)
{
  for (int i=1; i<argc; ++i) {
    KisenIpxFile ipx(argv[i]);
    for (size_t j=0; j<ipx.size(); ++j) {
      std::cout << ipx.getPlayer(j, BLACK) << " " 
		<< ipx.getTitle(j, BLACK) << " "
		<< ipx.getRating(j, BLACK) << "  ";
      std::cout << ipx.getPlayer(j, WHITE) << " " 
		<< ipx.getTitle(j, WHITE) << " "
		<< ipx.getRating(j, WHITE) << "\n";
    }
  }

  return 0;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
