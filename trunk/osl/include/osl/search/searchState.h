/* searchState.h
 */
#ifndef SEARCHSTATE_H
#define SEARCHSTATE_H

#include "osl/search/killerMoveTable.h"
#include "osl/search/recordStack.h"
#include "osl/search/firstMoveThreatmate.h"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/state/hashEffectState.h"
#include "osl/container/moveStack.h"
#include "osl/repetitionCounter.h"
#include "osl/effect_util/neighboring8Direct.h"

namespace osl
{
  namespace search
  {
    /**
     * SearchFramework のうち，template parameter を含まない部分.
     */
    class SearchState
    {
    public:
      /** 再探索や，指手生成でより確率の高い手があったときに無視する範囲 */
      static const int ReSearchLimitMargin = 80;
    protected:
      HashEffectState state;
      typedef DualCheckmateSearcher<HashEffectState> checkmate_t;
      checkmate_t& checkmate_searcher;
      MoveStack& history;
      PathEncoding path;
      KillerMoveTable killer_moves;
      RepetitionCounter repetition_counter;
      RecordStack record_stack;
      int root_depth;
      int root_limit;
      int cur_limit;
    public:
      SearchState(const HashEffectState& s, 
		  checkmate_t& checker, MoveStack& moves);
      virtual ~SearchState();
      
      int curDepth() const { return history.size() - root_depth; }
      int curLimit() const { return cur_limit; }

      /**
       * state のコピーを行う.
       *
       * this->state は探索終了後も保存されるが，探索中に exception が起こると
       * 破壊されている
       */
      void setState(const HashEffectState& s, SimpleHashRecord **parent_record=0);
      virtual bool abort(Move) const;

      bool tryThreatmate() const 
      {
	const Move last_move = history.lastMove();
	if (! last_move.isNormal())
	  return false;
	const Position king = state.getKingPosition(state.getTurn());
	if (curDepth() == 1)
	  return FirstMoveThreatmate::isMember(last_move, king);
	return Neighboring8Direct::hasEffect
	  (state, last_move.ptypeO(), last_move.to(), king);

      }
    protected:
      /**
       * root で limitを閾値に探索を始めることを設定
       */
      void setRoot(int limit)
      {
	root_depth = history.size();
	root_limit = limit;
	cur_limit = limit;
      }
      /**
       * ApplyMoveの前に行うこと
       */
      void pushBeforeApply(Move move, SimpleHashRecord**record)
      {
	history.push(move);
	repetition_counter.push(state, move);
	record_stack.push(record);
      }
      /**
       * ApplyMoveの後に行うこと
       */
      void popAfterApply()
      {
	record_stack.pop();
	repetition_counter.pop();
	history.pop();
      }
      void addLimit(int limit) { cur_limit += limit; assert(cur_limit >= 0); }
      void subLimit(int limit) { cur_limit -= limit; }
      /** debug 用途 */
      void checkPointSearchAllMoves();
    };
  } // namespace search
} // namespace osl

#endif /* SEARCHSTATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
