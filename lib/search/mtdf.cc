/* mtdf.cc
 */
#include "osl/search/mtdf.h"
#include "osl/search/mtdf.tcc"
#include "osl/search/simpleHashTable.h"
#include "osl/eval/ppair/piecePairPieceEval.h"
#include "osl/eval/progressEval.h"
#include "osl/eval/eachPlayerProgressEval.h"
#include "osl/eval/pieceEval.h"
#include "osl/category/standardMoveGenerator.h"

namespace osl
{
  namespace search
  {
    template class MTDF<PieceEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
    template class MTDF<eval::PiecePairPieceEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
    template class MTDF<eval::ProgressEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
    template class MTDF<eval::EachPlayerProgressEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;

  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
