/* nearKing24Squared.h
 */
#ifndef H_ESTIMATOR_NEARKING24SQUARED
#define H_ESTIMATOR_NEARKING24SQUARED

#include "osl/checkmate/h_seed/nearKing24.h"
#include "osl/stat/sparseInstance.h"
#include "osl/state/numEffectState.h"
#include "osl/misc/carray.h"

namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      struct NearKing24Squared
      {
	typedef h_seed::NearKing24Squares seed_t;
	/** 攻撃側の move に対する proof_number と disproof_number を予想する */
	static void attackH(Player attacker, NumEffectState& state, Move move, 
			    unsigned int& proof_number, unsigned int& disproof_number)
	{
	  estimate(attacker, state, move, proof_number, disproof_number);
	}
      
	/** 防御側の move に対する proof_number と disproof_number を予想する */
	static void defenseH(Player attacker, NumEffectState& state, Move move, 
			     unsigned int& proof_number, unsigned int& disproof_number)
	{
	  proof_number = 1;
	  disproof_number = 1;
#if 0
	  estimate(attacker, state, move, proof_number, disproof_number);
#endif
	}
	enum { wlength = seed_t::MAX_INDEX };
	typedef CArray<double,wlength> weights_t;
	static weights_t proof_weights;
	static weights_t disproof_weights;
	static double proof_intercept, disproof_intercept;
	static int max;
	static int saturate(double v)
	{
	  const int val = static_cast<int>(v);
	  return std::max(1, std::min(max, val));
	}
	static void estimate(Player attacker, NumEffectState& state, Move move, 
			     unsigned int& proof_number, unsigned int& disproof_number);
	static void estimate(Player attacker, const NumEffectState& state, 
			     unsigned int& proof_number, unsigned int& disproof_number);

	static void load(const char *filename, weights_t& w, double& intercept);
	static void init(const char *proof_weights_filename, 
			 const char *disproof_weights_filename);
      };

    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl

#endif /* H_ESTIMATOR_NEARKING24SQUARED */
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
