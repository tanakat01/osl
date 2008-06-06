/* pin.h
 */

#ifndef EVAL_EXPERIMENTAL_PIN_H
#define EVAL_EXPERIMENTAL_PIN_H

#include "osl/ptype.h"
#include "osl/misc/carray.h"
#include "osl/state/numEffectState.h"
#include "osl/eval/experimental/weights.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      class Pin
      {
	static CArray<int, PTYPE_SIZE> table;
      public:
	Pin() { };
	static void setUp(const Weights &weights);
	int eval(const NumEffectState &state,
		 PieceMask black_mask, PieceMask white_mask) const;
      };
    }
  }
}
#endif // EVAL_EXPERIMENTAL_PIN_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
