/* ptypeO3x3.cc
 */
#include "osl/checkmate/h_estimator/ptypeO3x3.h"
#include <iostream>

osl::checkmate::h_estimator::PtypeOTable3x3
osl::checkmate::h_estimator::PtypeO3x3::proofWeights;
osl::checkmate::h_estimator::PtypeOTable3x3
osl::checkmate::h_estimator::PtypeO3x3::disproofWeights;;

osl::checkmate::h_estimator::
PtypeOTable3x3::PtypeOTable3x3()
{
  for (int i=0; i<PTYPEO_MAX-PTYPEO_MIN; ++i)
    weights[i] = 0.0;
}

void osl::checkmate::h_estimator::
PtypeOTable3x3::readText(std::istream& is)
{
  // TODO: この辺 CheckEval.pm と連携が必要
  for (int i=PTYPE_EMPTY; i<=PTYPE_MAX; ++i)
  {
    // 黒の駒
    double w;
    is >> w;
    weights[i-PTYPEO_MIN] = w;
    weights[NEW_PTYPEO(WHITE,i)-PTYPEO_MIN] = w; // 白にもコピー(PTYPE_EMPTYなど)
  }
  for (int i=PPAWN; i<=PTYPE_MAX; ++i)
  {
    // 白の駒
    double w;
    is >> w;
    weights[NEW_PTYPEO(WHITE,i)-PTYPEO_MIN] = w;
    assert(is);
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
