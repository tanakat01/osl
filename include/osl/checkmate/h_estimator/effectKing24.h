/* effectKing24.h
 */
#ifndef CHECKEVAL_EFFECTKING24
#define CHECKEVAL_EFFECTKING24

#include "osl/checkmate/h_seed/effectKing24.h"
#include "osl/checkmate/h_estimator/effectKing24.h"
#include "osl/stat/sparseInstance.h"
#include "osl/state/numEffectState.h"
#include "osl/eval/pieceEval.h"
#include "osl/misc/carray.h"
#include "osl/pieceStand.h"
#include <iosfwd>

namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      struct EffectKing24
      {
	typedef h_seed::EffectKing24 seed_t;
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
	typedef CArray<Offset,24> index2offset_t;
	static index2offset_t black_index2offset, white_index2offset;
	static int saturate(double v)
	{
	  const int val = static_cast<int>(v);
	  return std::max(1, std::min(max, val));
	}
	/** move を指す前 */
	static void estimate(Player attacker, NumEffectState& state, Move move, 
			     unsigned int& proof_number, unsigned int& disproof_number);
	/** move を指した後 */
	static void estimate(Player attacker, const NumEffectState& state,
			     unsigned int& proof_number, unsigned int& disproof_number);

	static void load(const char *filename, weights_t& w, double& intercept);
	static void init(const char *proof_weights_filename, 
			 const char *disproof_weights_filename);
      };

    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl

#endif /* CHECKEVAL_EFFECTKING24 */
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
