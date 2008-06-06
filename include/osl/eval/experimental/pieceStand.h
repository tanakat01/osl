/* pieceStand.h
 */

#ifndef EVAL_EXPERIMENTAL_PIECESTAND_H
#define EVAL_EXPERIMENTAL_PIECESTAND_H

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
      class PieceStand
      {
	static CArray<int, PTYPE_SIZE> table;
      public:
	enum { DIM = 7 };
	PieceStand() { };
	static void setUp(const Weights &weights);
	int eval(const NumEffectState &state) const;
	int evalWithUpdate(const NumEffectState &state,
			   Move moved, int last_value) const;
      };
    }
  }
}
#endif // EVAL_EXPERIMENTAL_PIECESTAND_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
