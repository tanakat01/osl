#include "osl/moveLogProbVector.h"

namespace osl{
  std::ostream& operator<<(std::ostream& os,MoveLogProbVector const& mv){
    os<< "LogProbVectorn" << std::endl;
    for(size_t i=0;i<mv.size();i++){
      os<<mv[i]<<std::endl;
    }
    return os<<std::endl;
  }
}

