#include "osl/trace.h"
OSL_TRACE;

#include <iostream>
#include <iomanip>
#include "osl/numBitmapEffect.h"
namespace osl{
#if 0
  std::ostream& operator<<(std::ostream& os,const NumBitmapEffect& effectMask){
    return os << '(' << std::setbase(16) << std::setfill('0') 
	      << std::setw(4) << effectMask.getMask(1)
	      << std::setw(8) << effectMask.getMask(0) << std::setbase(10) << ')';
  }
#endif  
}
