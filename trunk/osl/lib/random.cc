#include "osl/trace.h"
OSL_TRACE;

#include "osl/random.h"
#include <boost/random/mersenne_twister.hpp>

unsigned int osl::random()
{
  static boost::mt11213b mtRandom;
  return mtRandom();
}
