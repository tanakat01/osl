/* attackStand.cc
 */
#include "osl/checkmate/h_estimator/attackStand.h"

osl::checkmate::h_estimator::
StandWeight::StandWeight()
{
  for (int i=0; i<PTYPE_MAX; ++i)
    weights[i] = 0.0;
}

osl::checkmate::h_estimator::StandWeight 
osl::checkmate::h_estimator::AttackStand::proofWeights;

osl::checkmate::h_estimator::StandWeight 
osl::checkmate::h_estimator::AttackStand::disproofWeights;


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
