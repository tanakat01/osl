#include "board.h"
std::ostream& operator<<(std::ostream& os,const Position pos){
  if(pos==OFFBOARD)
    return os << "OFF";
  else if(pos==NOTUSED)
    return os << "NON";
  return os << getX(pos) << '-' << getY(pos);
}

std::ostream& operator<<(std::ostream& os,const Offset off){
  return os << "offset(" << static_cast<int>(off) << ')';
}

std::ostream& operator<<(std::ostream& os,const Xmask mask){
  for(int i=1;i<=9;i++)
    os << ((static_cast<int>(mask)>>(i))&1);
  return os;
}
