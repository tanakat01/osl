// pieceValues.cc
#include "osl/container/pieceValues.h"
#include "osl/state/simpleState.h"
#include <iostream>
#include <iomanip>

osl::container::
PieceValues::PieceValues()
{
}

osl::container::
PieceValues::~PieceValues()
{
}

int osl::container::
PieceValues::sum() const
{
  int result = 0;
  for (unsigned int i=0; i<capacity(); ++i)
  {
    result += operator[](i);
  }
  return result;
}

void osl::container::
PieceValues::showValues(std::ostream& os, const SimpleState& state) const
{
  for (int y=1;y<=9;y++) {
    os << y;  
    for (int x=9;x>0;x--) {
      const Piece piece = state.getPieceOnBoard(Position(x,y));
      os << std::setw(7);
      if (piece.isEmpty())
	os << 0;
      else
	os << (*this)[piece.number()];
    }
    os << std::endl;
  }
  os << "black stand: ";
  for (int i=0; i<Piece::SIZE; ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if(piece.isEmpty()) continue;
    if ((piece.owner() == BLACK)
	&& (piece.position().isPieceStand()))
      os << piece.ptype() << " " << (*this)[piece.number()] << " ";
  }
  os << "\n";
  os << "white stand: ";
  for (int i=0; i<Piece::SIZE; ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if(piece.isEmpty()) continue;
    if ((piece.owner() == WHITE)
	&& (piece.position().isPieceStand()))
      os << piece.ptype() << " " << (*this)[piece.number()] << " ";
  }
  os << "\n";
  os << "total: " << sum() << "\n";
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
