/* bitXmask.cc
 */
#include "osl/bitXmask.h"
#include <iostream>

osl::BoardTable::BoardTable(){
  setMask.fill();
  for(int x=9;x>0;x--)
    for(int y=1;y<=9;y++){
      const Position pos(x,y);
      setMask[pos.index()]=1<<x;
    }
}

osl::BoardTable::~BoardTable(){
}

std::ostream& osl::operator<<(std::ostream& os,const BitXmask mask){
  for(int i=1;i<=9;i++)
    os << ((static_cast<int>(mask)>>(i))&1);
  return os;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
