/* slowEval.cc
 */
#include "osl/checkmate/h_estimator/slowEval.h"
#include "osl/stat/sparseInstance.h"
#include "osl/doUndoMoveLock.h"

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
      proof_number
	= saturate(values.dot_product(proof.weights, proof.intercept),
		   proof.max);
    if (disproof.weights)
      disproof_number
	= saturate(values.dot_product(disproof.weights, disproof.intercept),
		   disproof.max);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
