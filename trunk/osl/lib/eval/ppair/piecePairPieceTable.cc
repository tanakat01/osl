/* piecePairPieceTable.cc
 */
#include "osl/eval/ppair/piecePairPieceEval.h"
#include "osl/eval/ppair/piecePairRawEval.h"
#include "osl/eval/ppair/piecePairEval.tcc"
#include "osl/eval/pieceEval.h"
#include <boost/static_assert.hpp>
#include <iostream>
#include <iomanip>

namespace osl
{
  namespace eval
  {
    namespace ppair
    {
      template class PiecePairEvalTableBase<PiecePairPieceTable>;
      template class PiecePairEval<PiecePairPieceEval,PiecePairPieceTable>;
    } // namespace ppair
  } // namespace eval
} // namespace osl

osl::eval::ppair::
PiecePairPieceTable::PiecePairPieceTable()
{
}

osl::eval::ppair::
PiecePairPieceTable::~PiecePairPieceTable()
{
}


bool osl::eval::ppair::
PiecePairPieceTable::
setUp(const char *filename) const
{
  if (! PiecePairRawTable::Table.loadFromBinaryOnce(filename))
    return false;

  for (unsigned int i=0; i<maxPairIndex; ++i)
  {
    values[i] = PiecePairRawTable::Table.value(i);
  }

  for (int y=1; y<=9; ++y)
  {
    for (int x=1; x<=9; ++x)
    {
      const Position position(x,y);
      for (int p=PTYPEO_MIN; p<=PTYPEO_MAX; ++p)
      {
	const PtypeO ptypeo = static_cast<PtypeO>(p);
	if (! isPiece(ptypeo))
	  continue;
	const unsigned int index = indexOf(position, ptypeo);
	values[indexOf(index, index)] += Ptype_Eval_Table.value(ptypeo);
      }
    }
  }
  return true;
}

/* ------------------------------------------------------------------------- */

void osl::eval::ppair::PiecePairEvalBase::
showValues(std::ostream& os, const SimpleState& state, const container::PieceValues& values)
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

void osl::eval::ppair::PiecePairPieceEval::
setValues(const SimpleState& state, container::PieceValues& values) 
{
  base_t::setValues(state, values);
  // 速度は無視
  for (int i=0; i<Piece::SIZE; i++) 
  {
    const Piece piece = state.getPieceOf(i);
    if (piece.isOnBoard())
      continue;
    values[i] += Ptype_Eval_Table.value(piece.ptypeO());
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
