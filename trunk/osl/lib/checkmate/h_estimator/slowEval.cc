#include "osl/trace.h"
OSL_TRACE;

/* slowEval.cc
 */
#include "osl/checkmate/h_estimator/slowEval.h"
#include "osl/stat/sparseInstance.h"
#include "osl/doUndoMoveLock.h"
#include "osl/stl/slist.h"
#include <boost/shared_array.hpp>
#include <fstream>
#include <iostream>
namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      boost::scoped_ptr<h_seed::Features> SlowEval::eval;
      LinearWeights SlowEval::attack_proof;
      LinearWeights SlowEval::attack_disproof;
      LinearWeights SlowEval::defense_proof;
      LinearWeights SlowEval::defense_disproof;
    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl

namespace
{
  void load(unsigned int length,
	    const char *filename, osl::checkmate::h_estimator::LinearWeights& w)
  {
    typedef boost::shared_array<double> array_t;
    static osl::slist<array_t> arrays;
    if (! filename)
      return;
    array_t weights(new double[length]);
    arrays.push_front(weights);
    std::ifstream is(filename);
    assert(is);
    for (unsigned int i=0; i<length; ++i)
    {
      is >> weights[i];
    }
    assert(is);
    w.weights = &weights[0];
    w.intercept = 0.0;		// intercept may not exist
    is >> w.intercept;
    double dummy;
    if (is >> dummy)
    {
      std::cerr << "additional data found in " << filename << "\n"
		<< dummy << "\n";
      assert(0);
    }
  }
}

void osl::checkmate::h_estimator::SlowEval::
init(const char *ap, const char *ad, const char *dp, const char *dd)
{
  const unsigned int length = eval->maxIndex();
  load(length, ap, attack_proof);
  load(length, ad, attack_disproof);
  load(length, dp, defense_proof);
  load(length, dd, defense_disproof);
}

void osl::checkmate::h_estimator::SlowEval::
estimate(const LinearWeights& proof, const LinearWeights& disproof,
	 Player attacker, const state_t& state, Move move, 
	 unsigned int& proof_number, unsigned int& disproof_number)
{
  proof_number = 1;
  disproof_number = 1;
  if (proof.weights || disproof.weights)
  {
    DoUndoMoveLock lock(const_cast<NumEffectState&>(state), move);
    eval->init(state, alt(attacker));
    const stat::SparseInstance values = eval->makeInstance();
    if (proof.weights)
    {
      const double d = values.dot_product(proof.weights, proof.intercept);
      proof_number = saturate(d, proof.max);
    }
    if (disproof.weights)
    {
      const double d = values.dot_product(disproof.weights, disproof.intercept);
      disproof_number = saturate(d, disproof.max);
    }
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
