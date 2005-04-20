/* nullWindowSearch.cc
 */
#include "osl/search/nullWindowSearch.h"
#include "osl/search/nullWindowSearch.tcc"
#include "osl/search/searchFramework.tcc"
#include "osl/eval/progressEval.h"
#include "osl/eval/eachPlayerAttackDefense.h"
#include "osl/eval/pieceEval.h"
#include "osl/category/standardMoveGenerator.h"

namespace osl
{
  namespace search
  {
    template class NullWindowSearch<PieceEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
    template class NullWindowSearch<eval::ProgressEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
    template class NullWindowSearch<eval::EachPlayerAttackDefense,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;

    template class SearchFramework<PieceEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
    template class SearchFramework<eval::ProgressEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
    template class SearchFramework<eval::EachPlayerAttackDefense,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
