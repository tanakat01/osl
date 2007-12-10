#include "osl/misc/random.h"
#include <boost/random/mersenne_twister.hpp>
#include <time.h>
unsigned int osl::misc::random()
{
  static boost::mt11213b mt_random;
  return mt_random();
}

unsigned int osl::misc::time_seeded_random()
{
  static boost::mt11213b mt_random(time(0));
  return mt_random();
}
