/* mtdf.cc
 */
#include "osl/search/mtdf.tcc"
#include "osl/search/simpleHashTable.h"
#include "osl/search/searchFramework.tcc"
#include "osl/search/nullWindowSearch.tcc"
#include "osl/search/nullWindowSearch.tcc"
#include "osl/category/fullWidth.h"
#include "osl/evalHashEffectState.h"
namespace osl
{
  namespace search
  {
#if 0
    template SearchFramework<EvalHashEffectState, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>::setState(EvalHashEffectState const&);
#else
    template class SearchFramework<EvalHashEffectState, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>;
#endif
    template class NullWindowSearch<EvalHashEffectState, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>;
    template int NullWindowSearch<EvalHashEffectState, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>::nullWindowSearch<(Player)0>(int, MoveLogProb const&, int);
    template int NullWindowSearch<EvalHashEffectState, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>::nullWindowSearch<(Player)-1>(int, MoveLogProb const&, int);
    template NullWindowSearch<EvalHashEffectState, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>::NullWindowSearch(EvalHashEffectState const&, checkmate::DualCheckMateSearcher<HashState<NumSimpleEffect<PawnMaskState> >, checkmate::DominanceTable, checkmate::LibertyEstimator, checkmate::PieceCost>&, MoveStack&, SimpleHashTable*, SearchRecorder const&);
    template NullWindowSearch<EvalHashEffectState, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>::~NullWindowSearch();
    template Move MTDF<EvalHashEffectState, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>::computeBestMoveOfPlayer<(Player)0>(int, Move);
    template Move MTDF<EvalHashEffectState, category::CategoryList<category::FullWidth, category::NullCategory>, SimpleHashTable, SearchRecorder, FullWidthMoveProbability>::computeBestMoveOfPlayer<(Player)-1>(int, Move);

  }
}
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
