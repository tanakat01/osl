#ifndef _HASH_TCC
#define _HASH_TCC

#include "osl/hash.h"
#include <iostream>
template<class State>
bool osl::HashState<State>::isConsistent(bool showError) const
{
  if (!State::isConsistent(showError)) 
    return false;
  if (hash != HashKey::calcHash(*this))
  {
    if(showError) 
      std::cerr << "hash missmatch" << std::endl;
    return false;
  }
  PieceStand blackStand;
  for (int num=0;num<40;num++)
  {
    if (getOffBoardMask(BLACK).isSet(num))
      blackStand.add(numTable.getPtype(num));
  }
  if (hash.blackStand() != blackStand)
  {
    if(showError) 
      std::cerr << "stand missmatch" << std::endl;
    return false;
  }
  return true;
}

template<class State>
void osl::HashState<State>::print(std::ostream& os) const {
  os << hash << std::endl;
  os<<static_cast<State>(*this);
}

template<class State> inline
bool operator!=(const osl::HashState<State>& s1, const osl::HashState<State>& s2){
  return !(s1==s2);
}

template<class State>
std::ostream& operator<<(std::ostream& os,const osl::HashState<State>& state){
  state.print(os);
  return os;
}

#endif /* _HASH_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
