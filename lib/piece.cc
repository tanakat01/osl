#include "osl/trace.h"
OSL_TRACE;

#include "osl/piece.h"
#include <boost/static_assert.hpp>
#include <iostream>
#include <stdexcept>

namespace osl{

BOOST_STATIC_ASSERT(sizeof(Piece) == 4);
// BOOST_STATIC_ASSERT((Piece)0xffffffffuL == 0xffffffffuL);

const CArray<unsigned int, 16> ptypeToNum = {{
  0,0,0,0,0,0,0,0,
  30,26,0,32,18,22,36,38,
}};

std::ostream& operator<<(std::ostream& os,const Piece piece)
{
  if (isPiece(piece))
    os << "Piece(" << getOwner(piece) << "," << getPtype(piece) 
	       << ",num=" << getNum(piece) 
	       << ",position=" << getPosition(piece) << ')';
  else if (piece == PIECE_EMPTY)
    os << "PIECE_EMPTY";
  else if (piece == PIECE_EDGE)
    os << "PIECE_EDGE";
  else
    os << "unkown piece?!";
  return os;
}

} // namespace osl

template<osl::Ptype T>
void osl::NumTable::initPtype(){
  for(int num=PtypeTraits<T>::indexMin;num<PtypeTraits<T>::indexLimit;num++){
    ptypes[num]=T;
  }
}
osl::NumTable::NumTable(){
#ifndef NDEBUG
  std::cerr << "NumTable" << OSL_WORDSIZE << "\n";
#endif
  initPtype<PAWN>();
  initPtype<LANCE>();
  initPtype<KNIGHT>();
  initPtype<SILVER>();
  initPtype<GOLD>();
  initPtype<KING>();
  initPtype<BISHOP>();
  initPtype<ROOK>();
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
