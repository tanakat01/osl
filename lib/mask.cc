#include "osl/mask.h"
#include <boost/static_assert.hpp>
#include <iostream>
#include <iomanip>

namespace osl
{
  // mask_t が必要なビットを表現できることの確認
#ifdef FAST_INT64
  BOOST_STATIC_ASSERT(sizeof(mask_t) == 8);
#  if 1
  BOOST_STATIC_ASSERT((static_cast<mask_t>(0x7fffffffffffffffuLL)
		       == 0x7fffffffffffffffuLL)));
#  endif
#else
  BOOST_STATIC_ASSERT(sizeof(mask_t) == 4);
  BOOST_STATIC_ASSERT((mask_t)0xffffffffuL
		      == 0xffffffffuL);
#endif
}

std::ostream& osl::operator<<(std::ostream& os,const osl::mask_t mask)
{
  return os << "mask(0x" << std::setbase(16) <<
    static_cast<osl::mask_int_t>(mask) << std::setbase(10) << ')';
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

