/* kingPosition.cc
 */
#include "osl/checkmate/h_estimator/kingPosition.h"
#include <iostream>

osl::checkmate::h_estimator::KingTable
osl::checkmate::h_estimator::KingPosition::proofWeights;
osl::checkmate::h_estimator::KingTable
osl::checkmate::h_estimator::KingPosition::disproofWeights;;

osl::checkmate::h_estimator::
KingTable::KingTable()
{
  for (int i=0; i<POSITION_SIZE; ++i)
    weights[i] = 0.0;
}

void osl::checkmate::h_estimator::
KingTable::readText(std::istream& is)
{
#if 0
  double defaultValue;
  is >> defaultValue;
  for (int i=0; i<POSITION_SIZE; ++i)
    weights[i] = defaultValue;
#endif
  // TODO: この辺 CheckEval.pm と連携が必要
  for (int x=1; x<=9; ++x)
  {
    for (int y=1; y<=5; ++y)
    {
      is >> weights[newPosition(x,y)];
      if (! is)
	std::cerr << "KingTable read fail " << x << " " << y << "\n";
    }
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
