#include "osl/moveLogProbVector.h"

namespace osl{
  std::ostream& operator<<(std::ostream& os,MoveLogProbVector const& mv){
    os<< "LogProbVector" << std::endl;
    for(MoveLogProbVector::const_iterator p=mv.begin(); p!=mv.end(); ++p)
    {
      os << *p << std::endl;
    }
    return os << std::endl;
  }
}

