/* mtdf.cc
 */
#include "osl/search/mtdf.tcc"
#include "osl/search/simpleHashTable.h"
#include "osl/search/searchFramework.tcc"
#include "osl/search/nullWindowSearch.tcc"
#include "osl/category/fullWidth.h"
#include "osl/eval/pieceEval.h"
#include "osl/state/hashEffectState.h"

#ifdef __APPLE__

namespace osl
{
  namespace search
  {
    template class SearchFramework<PieceEval, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>;
    template class NullWindowSearch<PieceEval, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>;
    template int NullWindowSearch<PieceEval, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>::nullWindowSearch<(Player)0>(int, MoveLogProb const&, int);
    template int NullWindowSearch<PieceEval, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>::nullWindowSearch<(Player)-1>(int, MoveLogProb const&, int);
    template NullWindowSearch<PieceEval, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>::NullWindowSearch(PieceEval const&, checkmate::DualCheckmateSearcher<HashState<NumSimpleEffect<PawnMaskState> >, checkmate::DominanceTable, checkmate::LibertyEstimator, checkmate::PieceCost>&, MoveStack&, SimpleHashTable*, SearchRecorder const&);
    template NullWindowSearch<PieceEval, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>::~NullWindowSearch();
    template Move MTDF<PieceEval, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>::computeBestMoveOfPlayer<(Player)0>(int, Move);
    template Move MTDF<PieceEval, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>::computeBestMoveOfPlayer<(Player)-1>(int, Move);

  }
}

#endif /* __APPLE__ */
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
