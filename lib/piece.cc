#include "piece.h"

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
  return csaShow(os,getPtype(piece));
}
std::ostream& operator<<(std::ostream& os,const PieceMask pieceMask){
  os << "PieceMask(";
  for(int i=0;i<32;i++)
    os << ((pieceMask.getMask0()>>i)&1);
  os << ',';
  for(int i=0;i<PIECE_SIZE-32;i++)
    os << ((pieceMask.getMask1()>>i)&1);
  return os << ')';
}
