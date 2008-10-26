#ifndef EVAL_EXPERIMENTAL_PROGRESS_H
#define EVAL_EXPERIMENTAL_PROGRESS_H

#include "osl/misc/carray.h"
#include "osl/progress/progress16.h"
#include "osl/eval/experimental/weights.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      class ProgressBonus
      {
      public:
	enum { DIM = 256 };
	static int eval(Progress16 black, Progress16 white);
	static void setUp(const Weights &weights);
      private:
	static int index(Progress16 black, Progress16 white)
	{
	  return black.value() * 16 + white.value();
	}
	static CArray<int, 256> table;
      };
    }
  }
}

#endif // EVAL_EXPERIMENTAL_PROGRESS_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

