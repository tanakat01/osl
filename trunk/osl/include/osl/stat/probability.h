/* probability.h
 */
#ifndef _STAT_PROBABILITY_H
#define _STAT_PROBABILITY_H

#include <algorithm>
#include <cmath>
namespace osl
{
  namespace stat
  {
    struct Probability
    {
      unsigned int numerator, denominator;
      explicit Probability(unsigned int n=0, unsigned int d=0)
	: numerator(n), denominator(d)
      {
      }
      double probability(double stabilizer=1.0) const
      {
	return std::max(stabilizer,numerator-stabilizer)
	  / (std::max(stabilizer,static_cast<double>(denominator)));
      }
      double minusLogProbability(unsigned int stabilizer=1u) const
      {
	const double prob = probability(stabilizer);
	return -log(prob)/log(2.0);
      }
    };
  } // namespace ppair
} // namespace osl

#endif /* _STAT_PROBABILITY_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:


