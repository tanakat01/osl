#include "osl/trace.h"
OSL_TRACE;

#include "osl/piece.h"
#include "osl/move.h"
#include <boost/static_assert.hpp>

namespace osl{

BOOST_STATIC_ASSERT(sizeof(Move) == 4);
// BOOST_STATIC_ASSERT((Move)0xffffffffuL == 0xffffffffuL);

} //namespace osl

bool osl::isValid(Move m)
{
  const Position from = getFrom(m);
  if (! (isOffBoard(from) || isOnBoard(from)))
    return false;
  const Position to = getFrom(m);
  if (! (isOffBoard(to) || isOnBoard(to)))
    return false;
  return isValid(getPtype(m))
    && isValid(getCapturePtype(m))
    && getCapturePtype(m)!=KING
    && isValid(getPlayer(m));
}


std::ostream& osl::operator<<(std::ostream& os,const Move move)
{
  if (move == MOVE_INVALID)
      return os << "MOVE_INVALID";
  const Player turn=getPlayer(move);
  if(getFrom(move)==OFFBOARD){
    os << "Drop(" << turn << "," << getPtype(move) << "," << getTo(move) << ")";
  }
  else
  {
    const Ptype capturePtype=getCapturePtype(move);
    os << "Move(" << turn << "," << getPtype(move) << "," 
       << getFrom(move) << "->" << getTo(move) ;
    if (getPromoteMask(move))
      os << ",promote";
    if (capturePtype!=PTYPE_EMPTY)
      os << ",capture=" << capturePtype;
    os << ")";
  }
  return os;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
