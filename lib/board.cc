#include "osl/trace.h"
OSL_TRACE;

#include "osl/board.h"
#include "osl/position.h"
#include <iostream>

bool osl::isValid(const Position pos)
{
  return isOffBoard(pos) || isOnBoard(pos);
}

std::ostream& osl::operator<<(std::ostream& os,const Position pos)
{
  if(isOffBoard(pos))
    return os << "OFF";
  return os << "Position(" << getX(pos) << getY(pos) << ")";
}

std::ostream& osl::operator<<(std::ostream& os,const Offset off)
{
  return os << "offset(" << static_cast<int>(off) << ')';
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
