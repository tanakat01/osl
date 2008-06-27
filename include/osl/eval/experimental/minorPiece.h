/* testEval.h
 */

#ifndef EVAL_EXPERIMENTAL_MINORPIECE_H
#define EVAL_EXPERIMENTAL_MINORPIECE_H

#include "osl/misc/carray.h"
#include "osl/state/numEffectState.h"
#include "osl/eval/experimental/weights.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template <bool Opening>
      class PawnDrop
      {
      public:
	enum { DIM = 9 * 2, ONE_DIM = 9 };
      private:
	static CArray<int, 9> attack_table;
	static CArray<int, 9> defense_table;
      public:
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
	static int evalWithUpdate(const NumEffectState &state, Move moved,
				  int last_value);
      };

      class PawnDropOpening : public PawnDrop<true>
      {
      };
      class PawnDropEnding : public PawnDrop<false>
      {
      };
    }
  }
}

#endif // EVAL_EXPERIMENTAL_MINORPIECE_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
