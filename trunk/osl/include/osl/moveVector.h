#ifndef _MOVE_VECTOR_H
#define _MOVE_VECTOR_H
#include "osl/move.h"
#include "osl/fixedCapacityVector.h"
#include <iosfwd>
#include <iostream>
namespace osl
{
  class MoveVector : public FixedCapacityVector<Move,MoveMax>
  {
  };
  template<typename State>
  static inline bool isValidAll(State const& state,MoveVector const& moves) {
#if 0
    std::cerr <<  "moves.size=" << moves.size() << std::endl;
#endif
    for(MoveVector::const_iterator it=moves.begin();it!=moves.end();++it){
#if 0
      std::cerr <<  *it << std::endl;
#endif
      if(!state.isValidMove(*it)) return false;
    }
    return true;
  }
  std::ostream& operator<<(std::ostream& os,MoveVector const& mv);
} 
#endif // _MOVE_VECTOR_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
