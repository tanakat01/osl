#include "piece.h"
#include "move.h"

std::ostream& operator<<(std::ostream& os,const Move move){
  Player turn=getPlayer(move);
  Ptype capturePtype=getCapturePtype(move);
  if(getFrom(move)==OFFBOARD){
    os << "Put(" << turn << "," << getPtype(move) << "," << getTo(move) << ")";
  }
  else if(capturePtype==PTYPE_EMPTY){
    os << "Move(" << turn << "," << getPtype(move) << "," 
       << getFrom(move) << "->" << getTo(move) 
       << ",promote=" << getPromoteMask(move) << ")";
  }
  else{
    os << "Move(" << turn << "," << getPtype(move) << "," 
       << "capture=" << capturePtype << "," 
       << getFrom(move) << "->" << getTo(move) 
       << ",promote=" << getPromoteMask(move) << ")";
  }
  return os;
}
