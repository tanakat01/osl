#include "osl/trace.h"
OSL_TRACE;

#include "osl/piece.h"
#include "osl/pieceMask.h"
#include <boost/static_assert.hpp>
#include <iostream>
#include <iomanip>

BOOST_STATIC_ASSERT(sizeof(osl::PieceMask) == 8);

namespace osl
{
  // TODO: PieceMask32.cc §» PieceMask64.cc §À ¨Œ•
  bool operator==(const PieceMask &m1, const PieceMask &m2){
    return m1.getMask(0)==m2.getMask(0) && m1.getMask(1)==m2.getMask(1);
  }
  PieceMask operator&(const PieceMask &m1, const PieceMask &m2){
#if OSL_WORDSIZE == 64
    return PieceMask64(m1.getMask(0)&m2.getMask(0));
#elif OSL_WORDSIZE == 32
    return PieceMask32(m1.getMask(0)&m2.getMask(0),
		       m1.getMask(1)&m2.getMask(1));
#endif
  }

  std::ostream& operator<<(std::ostream& os,const PieceMask& pieceMask){
#if OSL_WORDSIZE == 64
    return os << '(' << std::setbase(16) << std::setfill('0') 
	      << std::setw(12) << (mask_int_t)pieceMask.getMask(0)
	      << std::setbase(10) << ')';
#elif OSL_WORDSIZE == 32
    return os << '(' << std::setbase(16) << std::setfill('0') 
	      << std::setw(4) << pieceMask.getMask(1)
	      << std::setw(8) << pieceMask.getMask(0) << std::setbase(10) << ')';
#endif
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
