#include "osl/mask.h"
#include <iostream>
#include <iomanip>
namespace std{
  ostream& operator<<(ostream& os,const osl::mask_t& mask){
    return os << "mask(0x" << std::setbase(16) <<
      static_cast<osl::mask_int_t>(mask) << std::setbase(10) << ')';
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

