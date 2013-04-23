/* boardKey128.cc
 */
#include "osl/hash/boardKey128.h"
#include "osl/misc/random.h"
#include <boost/foreach.hpp>
void osl::hash::HashKey128::setRandom()
{
  board64 = misc::Random<unsigned long long>::newValue() & ~static_cast<uint64_t>(1);
  board32 = misc::Random<unsigned int>::newValue();
}

osl::hash::HashKey128::StandHash::StandHash()
{
  BOOST_FOREACH(uint64_t& value, HashMajorPawn)
    value = misc::Random<unsigned long long>::newValue() & ~1ull;
  BOOST_FOREACH(uint64_t& value, HashPiece)
    value = misc::Random<unsigned long long>::newValue() & ~1ull;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
