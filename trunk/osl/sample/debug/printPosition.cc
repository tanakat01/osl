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
    Position p = Position::makeDirect(position);
    std::cout << p.x() << " " << p.y() << std::endl;
  }
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
