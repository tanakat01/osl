#include "osl/piece.h"
#include <boost/static_assert.hpp>
#include <iostream>
#include <stdexcept>

namespace osl{

BOOST_STATIC_ASSERT(sizeof(Piece) == 4);

const NumTable numTable;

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

std::ostream& csaShow(std::ostream& os, const Piece piece)
{
  if(isEdge(piece)){
    return os << "   ";
  }
  else if(isEmpty(piece)){
    return os << " * ";
  }
  os << getOwner(piece);
#ifndef NDEBUG
  if ((! isPiece(piece)) || (! isPiece(getPtype(piece))))
    throw std::runtime_error("csaShow oops");
  if (unpromote(getPtype(piece))!=numTable.getPtype(getNum(piece)))
  {
    std::cout << piece << ",ptype=" << getPtype(piece) 
	      << ",num=" << getNum(piece) << ",numtoPtype=" 
	      << numTable.getPtype(getNum(piece))  
	      << ",unpromote=" <<unpromote(getPtype(piece)) 
	      << std::endl;
    assert(0);
  }
#endif
  return csaShow(os,getPtype(piece));
}


} // namespace osl

template<osl::Ptype T>
void osl::NumTable::initPtype(){
  for(int num=PtypeTraits<T>::indexMin;num<PtypeTraits<T>::indexLimit;num++){
    ptypes[num]=T;
#if 0
    masks[num]=PtypeFuns<T>::indexMask;
#endif
  }
}
osl::NumTable::NumTable(){
  initPtype<PAWN>();
  initPtype<LANCE>();
  initPtype<KNIGHT>();
  initPtype<SILVER>();
  initPtype<GOLD>();
  initPtype<KING>();
  initPtype<BISHOP>();
  initPtype<ROOK>();
}

#if 0
class NumToPtypeTable{
 private:
  Ptype contents[PIECE_SIZE];
  template<Ptype T>
    void initPtype(){
    for(int num=PtypeTraits<T>::indexMin;num<PtypeTraits<T>::indexLimit;num++)
      contents[num]=T;
  }
 public:
  NumToPtypeTable() {
    initPtype<PAWN>();
    initPtype<LANCE>();
    initPtype<KNIGHT>();
    initPtype<SILVER>();
    initPtype<GOLD>();
    initPtype<KING>();
    initPtype<BISHOP>();
    initPtype<ROOK>();
  }
  const Ptype& operator[](int num) const{
    assert(validNum(num));
    return const_cast<Ptype&>(contents[num]);
  }
};
extern const NumToPtypeTable numToPtype;

class NumToMaskLowTable{
 private:
  mask_t contents[PIECE_SIZE];
  template<Ptype T>
    void initPtype(){
    for(int num=PtypeTraits<T>::indexMin;num<PtypeTraits<T>::indexLimit;num++)
      contents[num]=static_cast<mask_t>(PtypeFuns<T>::indexMask);
  }
 public:
  NumToMaskLowTable(){
    initPtype<PAWN>();
    initPtype<LANCE>();
    initPtype<KNIGHT>();
    initPtype<SILVER>();
    initPtype<GOLD>();
    initPtype<KING>();
    initPtype<BISHOP>();
    initPtype<ROOK>();
  }
  const mask_t& operator[](int num) const{
    assert(validNum(num));
    return const_cast<mask_t&>(contents[num]);
  }
};
extern const NumToMaskLowTable numToMaskLow;
#endif
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
