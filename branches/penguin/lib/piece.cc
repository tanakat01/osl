#include "osl/piece.h"
#include <boost/static_assert.hpp>
#include <iostream>
#include <stdexcept>

namespace osl
{
  BOOST_STATIC_ASSERT(sizeof(Piece) == 4);
} // namespace osl

std::ostream& osl::operator<<(std::ostream& os,const Piece piece)
{
  if (piece.isPiece())
    os << "Piece(" << piece.owner() << "," << piece.ptype() 
	       << ",num=" << piece.number() 
	       << ",position=" << piece.position() << ')';
  else if (piece == Piece::EMPTY())
    os << "PIECE_EMPTY";
  else if (piece == Piece::EDGE())
    os << "PIECE_EDGE";
  else
    os << "unkown piece?!";
  return os;
}



// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
