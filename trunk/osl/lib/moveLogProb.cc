#include "osl/trace.h"
OSL_TRACE;

#include "osl/moveLogProb.h"
#include <iostream>
#include <cassert>

namespace osl{
  std::ostream& operator<<(std::ostream& os,MoveLogProb const& moveLogProb){
    return os << "MoveLogProb("<< moveLogProb.getMove() << "," <<
      moveLogProb.getLogProb() << ")";
  }
}
