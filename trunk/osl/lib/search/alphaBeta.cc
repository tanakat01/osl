/* alphaBeta.cc
 */
#include "osl/search/alphaBeta.h"
#include "osl/search/alphaBeta.tcc"
#include "osl/search/simpleHashTable.h"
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
    template class AlphaBeta<PieceEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
    template class AlphaBeta<eval::PiecePairPieceEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
    template class AlphaBeta<eval::ProgressEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
    template class AlphaBeta<eval::EachPlayerProgressEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;

  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
