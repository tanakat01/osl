/* piecePairEvalBase.cc
 */
#include "osl/eval/ppair/piecePairEval.h"
#include "osl/container/pieceValues.h"
#include <iostream>
#include <iomanip>

void osl::eval::ppair::PiecePairEvalBase::
showValues(std::ostream& os, 
	   const SimpleState& state, const container::PieceValues& values)
{
  os << state;
  for (int y=1;y<=9;y++) {
    os << y;  
    for (int x=9;x>0;x--) {
      const Piece piece = state.getPieceOnBoard(Position(x,y));
      os << std::setw(7);
      if (piece.isEmpty())
	os << 0;
      else
	os << values[piece.number()];
    }
    os << std::endl;
  }
  os << "black stand: ";
  for (int i=0; i<Piece::SIZE; ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if ((piece.owner() == BLACK)
	&& (piece.position().isPieceStand()))
      os << piece.ptype() << " " << values[piece.number()] << " ";
  }
  os << "\n";
  os << "white stand: ";
  for (int i=0; i<Piece::SIZE; ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if ((piece.owner() == WHITE)
	&& (piece.position().isPieceStand()))
      os << piece.ptype() << " " << values[piece.number()] << " ";
  }
  os << "\n";
  os << "total: " << values.sum() << "\n";
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
