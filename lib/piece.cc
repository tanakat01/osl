#include "piece.h"

ostream& operator<<(ostream& os,const Piece piece){
  os << "Piece(" << getOwner(piece) << ',' << getPtype(piece) 
     << ",num=" << getNum(piece) 
     << ",position=" << getPosition(piece) << ')';
  return os;
}
