/* boardKey128.cc
 */
#include "osl/hash/boardKey128.h"
#include "osl/misc/random.h"

void osl::hash::HashKey128::setRandom()
{
  board64 = misc::Random<unsigned long long>::newValue() & ~static_cast<uint64_t>(1);
  board32 = misc::Random<unsigned int>::newValue();
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
