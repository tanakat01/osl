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

osl::checkmate::h_estimator::
StandWeightFirstPieceBonus::StandWeightFirstPieceBonus()
{
  for (int i=0; i<PTYPE_MAX; ++i)
    firstPieceBonus[i] = 0.0;
}

void osl::checkmate::h_estimator::
StandWeightFirstPieceBonus::readText(std::istream& is)
{
  is >> firstPieceBonus[PAWN];
  is >> firstPieceBonus[LANCE];
  is >> firstPieceBonus[KNIGHT];
  is >> firstPieceBonus[SILVER];
  is >> firstPieceBonus[GOLD];
  is >> firstPieceBonus[BISHOP];
  is >> firstPieceBonus[ROOK];
  normalWeights.readText(is);
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
