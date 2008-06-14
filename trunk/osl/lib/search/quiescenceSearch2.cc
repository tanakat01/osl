/* quiescenceSearch2.cc
 */
#include "osl/search/quiescenceSearch2.h"
#include "osl/search/quiescenceSearch2.tcc"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/eval/progressEval.h"
#include "osl/eval/experimental/testEval.h"

namespace osl
{
  template class search::QuiescenceSearch2<eval::ProgressEval>;

  template int search::QuiescenceSearch2<eval::ProgressEval>::searchProbCut<BLACK>(int, int, eval::ProgressEval const&, Move);
  template int search::QuiescenceSearch2<eval::ProgressEval>::searchProbCut<WHITE>(int, int, eval::ProgressEval const&, Move);

#ifdef USE_TEST_EVAL
  template class search::QuiescenceSearch2<eval::experimental::TestEval>;

  template int search::QuiescenceSearch2<eval::experimental::TestEval>::searchProbCut<BLACK>(int, int, eval::experimental::TestEval const&, Move);
  template int search::QuiescenceSearch2<eval::experimental::TestEval>::searchProbCut<WHITE>(int, int, eval::experimental::TestEval const&, Move);
#endif
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:


/* ------------------------------------------------------------------------- */
