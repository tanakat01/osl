/* attackStand.cc
 */
#include "osl/checkmate/h_estimator/attackStand.h"
#include <iostream>

osl::checkmate::h_estimator::
StandWeightCommons::StandWeightCommons()
{
  for (int i=0; i<PTYPE_MAX; ++i)
    weights[i] = 0.0;
}

void osl::checkmate::h_estimator::
StandWeightCommons::readText(std::istream& is)
{
  is >> weights[PAWN];
  is >> weights[LANCE];
  is >> weights[KNIGHT];
  is >> weights[SILVER];
  is >> weights[GOLD];
  is >> weights[BISHOP];
  is >> weights[ROOK];
}

osl::checkmate::h_estimator::
StandWeight::StandWeight()
{
}

osl::checkmate::h_estimator::
StandBinaryWeight::StandBinaryWeight()
{
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
