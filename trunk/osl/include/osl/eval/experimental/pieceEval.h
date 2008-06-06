/* pieceEval.h
 */

#ifndef EVAL_EXPERIMENTAL_PIECEEVAL_H
#define EVAL_EXPERIMENTAL_PIECEEVAL_H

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
      class PieceEval
      {
	static CArray<int, PTYPEO_SIZE> table;
      public:
	PieceEval() { };
	static void setUp(const Weights &weights);
	int eval(const NumEffectState &state) const;
	int evalWithUpdate(const NumEffectState &state,
			   Move moved, int last_value) const;
	static int value(PtypeO ptypeO);
      };
    }
  }
}
#endif // EVAL_EXPERIMENTAL_PIECEEVAL_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
