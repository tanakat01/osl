#include "osl/misc/random.h"
#include <boost/random/mersenne_twister.hpp>

unsigned int osl::misc::random()
{
  static boost::mt11213b mtRandom;
  return mtRandom();
}
