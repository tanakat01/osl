/* printPiece.cc
 */
#include "osl/position.h"
#include "osl/board.h"
#include <iostream>

using namespace osl;
int main()
{
  unsigned long position;
  while (std::cin >> position)
  {
    Position p = static_cast<Position>(position);
    std::cout << getX(p) << " " << getY(p) << std::endl;
  }
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
