#include <osl/board.h>
namespace osl{
BoardTable const boardTable;
std::ostream& operator<<(std::ostream& os,const Position pos){
  if(pos==OFFBOARD)
    return os << "OFF";
  return os << "Position(" << (10-getX(pos)) << getY(pos) << ")";
}

std::ostream& csaShow(std::ostream& os,const Position pos){
  if(pos==OFFBOARD)
    return os << "00";
  return os << (10-getX(pos)) << getY(pos);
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
