/* nearKing24.cc
 */
#include "osl/checkmate/h_estimator/nearKing24.h"
#include "osl/doUndoMoveLock.h"
#include <iostream>
#include <fstream>

using osl::stat::SparseElement;
using osl::stat::SparseInstance;

#if 0
// 後で復活
struct ValueMapping
{
  enum { STEPS = 20};
  
  CArray<int, STEPS> proofs;
  CArray<int, STEPS> disproofs;
  static int index(const double& val) 
  {
    const int result = static_cast<int>(floor((val+1.0)*10));
    return std::max(0, std::min(STEPS-1, result));
  }
  void mapTo(const double& value, unsigned int& proof, unsigned int& disproof)
  {
    const int index = ValueMapping::index(value);
    proof = proofs[index];
    disproof = disproofs[index];
  }
  void load(const char *filename)
  {
    std::ifstream is(filename);
    assert(is);
    for (int i=0; i<STEPS; ++i)
    {
      is >> proofs[i] >> disproofs[i];
    }
    assert(is);
  }
};

struct NearKing24Estimator
{
  /** 攻撃側の move に対する proof_number と disproof_number を予想する */
  static void attackH(Player attacker, SimpleState& state, Move move, 
		      unsigned int& proof_number, unsigned int& disproof_number)
  {
    proof_number = 1;
    disproof_number = 1;
    // estimate(attacker, state, move, proof_number, disproof_number);
  }
      
  /** 防御側の move に対する proof_number と disproof_number を予想する */
  static void defenseH(Player attacker, SimpleState& state, Move move, 
		       unsigned int& proof_number, unsigned int& disproof_number)
  {
    estimate(attacker, state, move, proof_number, disproof_number);
  }
  static CArray<double,NearKing24::MAX_INDEX> weights;
  static void estimate(Player attacker, SimpleState& state, Move move, 
		       unsigned int& proof_number, unsigned int& disproof_number)
  {
    DoUndoMoveLock lock(state, move);
    NearKing24 castle(state, alt(attacker));
    NearKing24::instance_t a = castle.make_instance();
    const double value = NearKing24::dot_product(a, &weights[0]);
    mapping.mapTo(value, proof_number, disproof_number);
  }

  static void init(const char *weights_filename, const char *mapping_filename)
  {
    std::ifstream is(weights_filename);
    assert(is);
    for (int i=0; i<NearKing24::MAX_INDEX; ++i)
    {
      is >> weights[i];
    }
    assert(is);
    mapping.load(mapping_filename);
  }
};
CArray<double,NearKing24::MAX_INDEX> NearKing24Estimator::weights;
ValueMapping NearKing24Estimator::mapping;
#endif
/* ------------------------------------------------------------------------- */

namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      CArray<double,NearKing24Estimator2::wlength> NearKing24Estimator2::proof_weights;
      CArray<double,NearKing24Estimator2::wlength> NearKing24Estimator2::disproof_weights;
      double NearKing24Estimator2::proof_intercept = 0.0;
      double NearKing24Estimator2::disproof_intercept = 0.0;
      const int NearKing24Estimator2::max;
    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl

void osl::checkmate::h_estimator::
NearKing24Estimator2::init(const char *proof_weights_filename, 
			   const char *disproof_weights_filename)
{
  load(proof_weights_filename, proof_weights, proof_intercept);
  load(disproof_weights_filename, disproof_weights, disproof_intercept);
}

void osl::checkmate::h_estimator::
NearKing24Estimator2::load(const char *filename, weights_t& w,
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
NearKing24Estimator2::estimate(Player attacker, NumEffectState& state, Move move, 
			       unsigned int& proof_number, unsigned int& disproof_number)
{
  DoUndoMoveLock lock(state, move);
  NearKing24 castle(state, alt(attacker));
  const SparseInstance a = castle.make_instance();
  const SparseInstance a2 = castle.make_instance2(a);

  // direct mapping
  proof_number = saturate(a2.dot_product(&proof_weights[0])
			  + proof_intercept);
  disproof_number = saturate(a2.dot_product(&disproof_weights[0])
			     + disproof_intercept);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
