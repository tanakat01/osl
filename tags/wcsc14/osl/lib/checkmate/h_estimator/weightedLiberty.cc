/* weightedLiberty.cc
 */
#include "osl/checkmate/h_estimator/weightedLiberty.h"
#include <iostream>

osl::checkmate::h_estimator::LibertyWeight3x3
osl::checkmate::h_estimator::WeightedLiberty3x3::proofWeights;
osl::checkmate::h_estimator::LibertyWeight3x3
osl::checkmate::h_estimator::WeightedLiberty3x3::disproofWeights;;

osl::checkmate::h_estimator::
LibertyWeight3x3::LibertyWeight3x3()
{
  assert(UL >= 0);
  for (int i=0; i<SHORT_DIRECTION_MAX; ++i)
    weights[i] = 0.0;
}

void osl::checkmate::h_estimator::
LibertyWeight3x3::readText(std::istream& is)
{
  is >> weights[UL];
  is >> weights[U];
  is >> weights[UR];
  is >> weights[L];
  is >> weights[R];
  is >> weights[DL];
  is >> weights[D];
  is >> weights[DR];
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
