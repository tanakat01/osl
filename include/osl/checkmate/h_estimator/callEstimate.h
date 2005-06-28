/* callEstimate.h
 */
#ifndef _CALLESTIMATE_H
#define _CALLESTIMATE_H

namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      template <class Esitmator>
      struct CallEstimate
      {
	Player attacker;
	const NumEffectState& state;
	unsigned int& proof_number;
	unsigned int& disproof_number;
	void operator()(Position /*last_to*/)
	{
	  Esitmator::estimate(attacker, state, proof_number, disproof_number);
	}
      };
    } // h_estimator
  } // checkmate
} // osl


#endif /* _CALLESTIMATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
