/* nearKing24Squared.cc
 */
#include "osl/checkmate/h_estimator/nearKing24Squared.h"
#include "osl/doUndoMoveLock.h"
#include <iostream>
#include <fstream>

using osl::stat::SparseElement;
using osl::stat::SparseInstance;

namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      CArray<double,NearKing24Squared::wlength> NearKing24Squared::proof_weights;
      CArray<double,NearKing24Squared::wlength> NearKing24Squared::disproof_weights;
      double NearKing24Squared::proof_intercept = 0.0;
      double NearKing24Squared::disproof_intercept = 0.0;
      const int NearKing24Squared::max;
    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl

void osl::checkmate::h_estimator::
NearKing24Squared::init(const char *proof_weights_filename, 
			   const char *disproof_weights_filename)
{
  load(proof_weights_filename, proof_weights, proof_intercept);
  load(disproof_weights_filename, disproof_weights, disproof_intercept);
}

void osl::checkmate::h_estimator::
NearKing24Squared::load(const char *filename, weights_t& w,
			   double& intercept)
{
  std::ifstream is(filename);
  assert(is);
  for (int i=0; i<wlength; ++i)
  {
    is >> w[i];
  }
  assert(is);
  is >> intercept;		// intercept may not exist
  double dummy;
  if (is >> dummy)
  {
    std::cerr << "additional data found in proof weights\n"
	      << dummy << "\n";
    assert(0);
  }
}

void osl::checkmate::h_estimator::
NearKing24Squared::estimate(Player attacker, NumEffectState& state, Move move, 
			       unsigned int& proof_number, unsigned int& disproof_number)
{
  DoUndoMoveLock lock(state, move);
  seed_t castle;
  castle.init(state, alt(attacker));
  const SparseInstance a = castle.makeInstance();

  // direct mapping
  proof_number = saturate(a.dot_product(&proof_weights[0])
			  + proof_intercept);
  disproof_number = saturate(a.dot_product(&disproof_weights[0])
			     + disproof_intercept);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
