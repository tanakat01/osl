#include <iostream>
#include "piece.h"

#if 0
const Ptype numToPtype[40]={
  PAWN,PAWN,PAWN,PAWN,PAWN,PAWN,PAWN,PAWN,PAWN,
  PAWN,PAWN,PAWN,PAWN,PAWN,PAWN,PAWN,PAWN,PAWN,
  KNIGHT,KNIGHT,KNIGHT,KNIGHT,SILVER,SILVER,SILVER,SILVER,
  GOLD,GOLD,GOLD,GOLD,KING,KING,
  LANCE,LANCE,LANCE,LANCE,BISHOP,BISHOP,RUKE,RUKE,
};
#else
const NumToPtypeTable numToPtype;
#endif

// 本当は singleton patternを使って書くべきだが
const unsigned int numToMaskLow[40]={
#if 1
  PtypeTraits<PAWN>::indexMask,
#else
  0x3ffff, 
#endif
  0x3ffff, 0x3ffff, 0x3ffff, 0x3ffff, 0x3ffff, 0x3ffff, 0x3ffff, 0x3ffff,
  0x3ffff, 0x3ffff, 0x3ffff, 0x3ffff, 0x3ffff, 0x3ffff, 0x3ffff, 0x3ffff, 0x3ffff,

  0x3c0000, 0x3c0000, 0x3c0000, 0x3c0000,
  0x3c00000, 0x3c00000, 0x3c00000, 0x3c00000, 
  0x3c000000, 0x3c000000, 0x3c000000, 0x3c000000, 
  0xc0000000, 0xc0000000, 
  0xf, 0xf, 0xf, 0xf, 
  0x30, 0x30, 0xc0, 0xc0,
};

const unsigned int ptypeToNum[16]={
  0,0,0,0,0,0,0,0,
  30,26,0,32,18,22,36,38,
};

std::ostream& operator<<(std::ostream& os,const Piece piece){
    return  os << "Piece(" << getOwner(piece) << "," << getPtype(piece) 
	       << ",num=" << getNum(piece) 
	       << ",position=" << getPosition(piece) << ')';
}

std::ostream& csaShow(std::ostream& os, const Piece piece){
  if(isEdge(piece)){
    return os << "   ";
  }
  else if(isEmpty(piece)){
    return os << " * ";
  }
  os << getOwner(piece);
#if 0
  assert( unpromote(getPtype(piece))==numToPtype[getNum(piece)] );
#else
  if( unpromote(getPtype(piece))!=numToPtype[getNum(piece)] ){
    std::cout << piece << ",ptype=" << getPtype(piece) 
	      << ",unpromote=" <<unpromote(getPtype(piece)) 
	      << "num=" << getNum(piece) << ",numtoPtype=" 
	      << numToPtype[getNum(piece)]  << std::endl;
    assert(0);
  }
#endif
  return csaShow(os,getPtype(piece));
}

std::ostream& operator<<(std::ostream& os,const PieceMask pieceMask){
  os << "PieceMask(";
  for(int i=0;i<32;i++)
    os << ((pieceMask.getMask(0)>>i)&1);
  os << ',';
  for(int i=0;i<PIECE_SIZE-32;i++)
    os << ((pieceMask.getMask(1)>>i)&1);
  return os << ')';
}

