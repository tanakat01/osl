#include "osl/piece.h"
#include "osl/pieceMask.h"
#include <boost/static_assert.hpp>
#include <iostream>
#include <iomanip>

BOOST_STATIC_ASSERT(sizeof(osl::PieceMask) == 8);

namespace osl
{
  std::ostream& operator<<(std::ostream& os,const PieceMask& pieceMask){
#if OSL_WORDSIZE == 64
    return os << '(' << std::setbase(16) << std::setfill('0') 
	      << std::setw(12) << pieceMask.getMask(0).value()
	      << std::setbase(10) << ')';
#elif OSL_WORDSIZE == 32
    return os << '(' << std::setbase(16) << std::setfill('0') 
	      << std::setw(4) << pieceMask.getMask(1).value()
	      << std::setw(8) << pieceMask.getMask(0).value() << std::setbase(10) << ')';
#endif
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
