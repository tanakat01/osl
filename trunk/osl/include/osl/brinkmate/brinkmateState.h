/* brinkmateState.h
 */
#ifndef OSL_BRINKMATE_BRINKMATESTATE_H
#define OSL_BRINKMATE_BRINKMATESTATE_H

#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/state/historyState.h"
#include "osl/container/moveStack.h"
#include "osl/stl/stack.h"

namespace osl
{
  namespace brinkmate
  {
    class BrinkmateState
    {
    public:
      typedef DualCheckmateSearcher<> checkmate_t;
    private:
      checkmate_t *checkmator;	// acquaintance
      HistoryState history;
      stack<int> defense_check;
      MoveStack moves;
      PathEncoding path;
    public:
      BrinkmateState();
      ~BrinkmateState();

      void init(const NumEffectState&);
      void init(checkmate_t&);
      
      void push(Move, bool is_defense_check);
      void pop();

      const checkmate::ProofDisproof testThreatmateState(int node);
      const checkmate::ProofDisproof testWinningState(int node);
      bool isEffectiveDefense(Move);
      bool isThreatmateState(int node);
      bool isWinningState(int node);

      int depth() const { return path.getDepth(); }
      int defenseCheckCount() const { return defense_check.top(); }
      int effectiveDepth() const { 
	return path.getDepth() - defenseCheckCount();
      }
      const NumEffectState& state() const { return history.state(); }
      Player turn() const { return state().getTurn(); }
      const Move lastMove() const { return moves.lastMove(); }
    };
  } // namespace brinkmate
} // namespace osl

#endif /* OSL_BRINKMATE_BRINKMATESTATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
