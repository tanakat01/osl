#include <osl/board.h>
#include <iostream>

namespace osl{
BoardTable const boardTable;
std::ostream& operator<<(std::ostream& os,const Position pos){
  if(pos==OFFBOARD)
    return os << "OFF";
  return os << "Position(" << getX(pos) << getY(pos) << ")";
}

std::ostream& csaShow(std::ostream& os,const Position pos){
  if(pos==OFFBOARD)
    return os << "00";
  return os << getX(pos) << getY(pos);
}


std::ostream& operator<<(std::ostream& os,const Offset off){
  return os << "offset(" << static_cast<int>(off) << ')';
}

std::ostream& operator<<(std::ostream& os,const BitXmask mask){
  for(int i=1;i<=9;i++)
    os << ((static_cast<int>(mask)>>(i))&1);
  return os;
}
}

osl::BoardTable::BoardTable(){
  std::fill(setMask,&setMask[POSITION_SIZE],0);
  for(int x=9;x>0;x--)
    for(int y=1;y<=9;y++){
      Position pos=newPosition(x,y);
      setMask[pos]=1<<x;
    }
}
