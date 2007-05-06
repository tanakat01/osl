/* quiescenceSearch2.cc
 */
#include "osl/search/quiescenceSearch2.h"
#include "osl/search/quiescenceSearch2.tcc"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/eval/progressEval.h"

namespace osl
{
  template class search::QuiescenceSearch2<eval::ProgressEval>;

  template int search::QuiescenceSearch2<eval::ProgressEval>::searchProbCut<BLACK>(int, int, eval::ProgressEval const&, Move);
  template int search::QuiescenceSearch2<eval::ProgressEval>::searchProbCut<WHITE>(int, int, eval::ProgressEval const&, Move);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:


/* ------------------------------------------------------------------------- */
