/* boardMask.cc
 */
#include "osl/container/boardMask.h"
#include <iostream>

std::ostream& osl::container::operator<<(std::ostream& os, const BoardMask& mask)
{
  for(int y=1; y<=9; ++y) {
    for(int x=9; x>=1; --x) {
      const Position p(x,y);
      os << mask.test(p);
    }
    os << std::endl;
  }
  return os;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
