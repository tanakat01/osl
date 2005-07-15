#ifndef BRINKMATE_SEARCHER_H
#define BRINKMATE_SEARCHER_H

#include "osl/state/hashEffectState.h"
#include "osl/checkmate/proofDisproof.h"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/apply_move/doUndoMoveStack.h"
namespace osl
{
  namespace brinkmate
  {
    using checkmate::ProofDisproof;
    /**
     * brinkmate searcher with iterative deepening
     */
    class Searcher
    {
      HashEffectState *state;
      /** n手必死まで探す */
      int depth;
      /** 詰めろの選別に使うノード数: 少ないと false negativeになる */
      int threatmate_node;
      /** 即詰に使うノード数: 少ないと false negativeになる */
      int checkmate_node;
      /** 受け側からの王手を読む数: 少ないと false positive になる */
      int defense_checkmove_count;
      /** 受け側からの即詰を読むノード数: 少ないと false positive になる */
      int defense_checkmate_node;
      DualCheckmateSearcher<> checkmator;
      DoUndoMoveStack<HashEffectState> move_stack;
      bool verbose;
    public:
      Searcher(Player attack, bool verbose);
      ~Searcher();
      
      /** iterative deepening, widening */
      bool search(HashEffectState&, int max_depth);
      bool search(HashEffectState&,
		  int depth, int tnode, int cnode,
		  int dcm, int rnode);

      bool attack(int depth);
      bool defense(int depth);

      bool isThreatmateState();
      bool isWinningState(int node);
    };
  } // namespace brinkmate
} // namespace osl

#endif /* BRINKMATE_SEARCHER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
