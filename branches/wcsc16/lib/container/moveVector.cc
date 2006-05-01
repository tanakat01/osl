#include "osl/container/moveVector.h"
#include <iostream>

namespace osl
{
  std::ostream& container::operator<<(std::ostream& os,MoveVector const& mv)
  {
    os<< "MoveVector" << std::endl;
    for(size_t i=0; i<mv.size(); i++){
      os << mv[i] << std::endl;
    }
    return os<<std::endl;
  }

}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
