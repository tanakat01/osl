/* mtdf.cc
 */
#include "osl/search/mtdf.h"
#include "osl/search/mtdf.tcc"
#include "osl/search/simpleHashTable.h"
#include "osl/eval/progressEval.h"
#ifdef USE_EACH_PLAYER_PROGRESS_PLAYER
#  include "osl/eval/eachPlayerAttackDefense.h"
#endif
#include "osl/eval/pieceEval.h"
#include "osl/category/standardMoveGenerator.h"

namespace osl
{
  namespace search
  {
    template class MTDF<PieceEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
    template class MTDF<eval::ProgressEval,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
#ifdef USE_EACH_PLAYER_PROGRESS_PLAYER
    template class MTDF<eval::EachPlayerAttackDefense,StandardMoveGenerator,
			SimpleHashTable,CountRecorder,RealizationProbability>;
#endif
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
