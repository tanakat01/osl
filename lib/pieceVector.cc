#include "osl/pieceVector.h"
#include <iostream>

namespace osl
{
  std::ostream& operator<<(std::ostream& os,PieceVector const& pv)
  {
    os<< "PieceVector" << std::endl;
    for(size_t i=0; i<pv.size(); i++){
      os << pv[i] << std::endl;
    }
    return os<<std::endl;
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
