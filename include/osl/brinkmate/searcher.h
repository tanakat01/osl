#ifndef BRINKMATE_SEARCHER_H
#define BRINKMATE_SEARCHER_H

#include "osl/brinkmate/brinkmateTable.h"

#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/state/hashEffectState.h"
#include "osl/apply_move/doUndoMoveStack.h"
namespace osl
{
  namespace checkmate
  {
    class ProofDisproof;
  } // namespace checkmate
  namespace brinkmate
  {
    /**
     * brinkmate searcher with iterative deepening
     */
    class Searcher
    {
      BrinkmateTable table;
      HashEffectState *state;
      Configuration root_conf;
      typedef DualCheckmateSearcher<> checkmate_t;
      checkmate_t checkmator;
      DoUndoMoveStack<HashEffectState> move_stack;
      int count;
      int verbose;
    public:
      Searcher(Player attack, int verbose);
      ~Searcher();
      
      /** iterative deepening, widening */
      bool search(HashEffectState&, int max_depth);
      BrinkmateResult search(HashEffectState&,
			     int depth, int tnode, int cnode,
			     int dcm, int rnode);

      BrinkmateResult attack(int depth, int defense_check);
      BrinkmateResult defense(int depth, int defense_check);

      bool isEffectiveDefense(Move);
      bool isThreatmateState();
      bool isWinningState(int node);
      const checkmate::ProofDisproof testThreatmateState();
      const checkmate::ProofDisproof testWinningState(int node);

      int depthLeft(int depth, int defense_check) const
      {
	return  root_conf.depth - depth + defense_check;
      }
      bool provedByRecord(int depth_left, const BrinkmateRecord&) const;
      bool disprovedByRecord(int depth_left, const BrinkmateRecord&) const;

    private:
      /** @return cut できる */
      bool attack(BrinkmateRecord *, Move, int depth, int defense_check);
      /** @return cut できる */
      bool defense(BrinkmateRecord *, Move, int depth, int defense_check);
      void setUpAttack(int depth_left, BrinkmateRecord *record);
      void setUpDefense(int depth_left, BrinkmateRecord *record);
    };
  } // namespace brinkmate
} // namespace osl

#endif /* BRINKMATE_SEARCHER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
