/* attackStand.cc
 */
#include "osl/checkmate/h_estimator/attackStand.h"
#include <iostream>

osl::checkmate::h_estimator::
StandWeight::StandWeight()
{
  for (int i=0; i<PTYPE_MAX; ++i)
    weights[i] = 0.0;
}

void osl::checkmate::h_estimator::
StandWeight::readText(std::istream& is)
{
  is >> weights[PAWN];
  is >> weights[LANCE];
  is >> weights[KNIGHT];
  is >> weights[SILVER];
  is >> weights[GOLD];
  is >> weights[BISHOP];
  is >> weights[ROOK];
}

osl::checkmate::h_estimator::StandWeight 
osl::checkmate::h_estimator::AttackStand::proofWeights;

osl::checkmate::h_estimator::StandWeight 
osl::checkmate::h_estimator::AttackStand::disproofWeights;


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
