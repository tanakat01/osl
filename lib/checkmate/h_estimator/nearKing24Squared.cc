#include "osl/trace.h"
OSL_TRACE;

/* nearKing24Squared.cc
 */
#include "osl/checkmate/h_estimator/nearKing24Squared.h"
#include "osl/checkmate/h_estimator/nearKing24.h"
#include "osl/checkmate/h_estimator/callEstimate.h"
#include "osl/applyMove.h"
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
      int NearKing24Squared::max = 20;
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
NearKing24Squared::estimate(Player attacker, const NumEffectState& state,
			    unsigned int& proof_number, unsigned int& disproof_number)
{
  typedef NearKing24::fixed_instance_t fixed_instance_t;
  fixed_instance_t a;
  NearKing24::makeFixedIndex(attacker, state, a);

  double proof = proof_intercept;
  double disproof = disproof_intercept;

  for (fixed_instance_t::const_iterator p=a.begin(); p!=a.end(); ++p)
  {
    assert(p->value);
    for (fixed_instance_t::const_iterator q=p; q!=a.end(); ++q)
    {
      assert(q->value);
      const int index = p->index*h_seed::NearKing24::MAX_INDEX + q->index;
      const int value = (p==q) ? p->value : p->value*q->value;
      assert(value);
      proof += value*proof_weights[index];
      disproof += value*disproof_weights[index];
    }
  }

  proof_number = saturate(proof); 
  disproof_number = saturate(disproof);
}

void osl::checkmate::h_estimator::
NearKing24Squared::estimate(Player attacker, NumEffectState& state, Move move, 
			    unsigned int& proof_number, unsigned int& disproof_number)
{
  CallEstimate<NearKing24Squared> helper = 
    {
      attacker, state, proof_number, disproof_number
    };
  ApplyMoveOfTurn::doUndoMove(state, move, helper);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
