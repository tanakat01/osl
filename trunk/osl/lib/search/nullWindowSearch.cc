/* nullWindowSearch.cc
 */
#include "osl/search/nullWindowSearch.h"
#include "osl/search/nullWindowSearch.tcc"
#include "osl/search/searchFramework.tcc"
#include "osl/eval/ppair/piecePairPieceEval.h"
#include "osl/eval/progressEval.h"
#include "osl/eval/eachPlayerProgressEval.h"
#include "osl/eval/pieceEval.h"
#include "osl/category/standardMoveGenerator.h"

namespace osl
{
  namespace search
  {
    template class NullWindowSearch<PieceEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
    template class NullWindowSearch<eval::PiecePairPieceEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
    template class NullWindowSearch<eval::ProgressEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
    template class NullWindowSearch<eval::EachPlayerProgressEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;

  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
