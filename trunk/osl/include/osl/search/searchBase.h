/* searchBase.h
 */
#ifndef _SEARCHBASE_H
#define _SEARCHBASE_H

#include "osl/search/searchRecorder.h"
#include "osl/search/searchTable.h"
#include "osl/search/realizationProbability.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/search/searchWindow.h"
#include "osl/search/fixedEval.h"
#include "osl/hash/hashCollision.h"
#include "osl/hash/hashKey.h"
#include "osl/state/numEffectState.h"
#include <cassert>
namespace osl
{
  namespace search
  {
    class SimpleHashTable;

    /**
     * MTDF と SearchFramework に共通の
     * 小物のメソッド.
     */
    template<typename Eval, typename MoveGenerator, 
	     typename Table, typename Recorder, typename Probabilities>
    struct SearchBase : protected FixedEval
    {
      // types
      typedef Eval eval_t;
    
      typedef MoveGenerator MoveGenerator_t; // 名前のつけ方どうする?
      typedef Probabilities Probabilities_t;
    protected:
      Recorder& recorder;
      Table *table;		// acquaintance
      /** 時間が何倍残っていたら次のiteration に進むか */
      double next_iteration_coefficient;
    public:
      SearchBase(Recorder& r, Table *t) 
	: recorder(r), table(t), next_iteration_coefficient(4)
      {
	assert(table);
	assert(winThreshold(BLACK) > eval_t::infty());
      }
      virtual ~SearchBase() {}
      virtual bool abort(Move) const { return false; }

      void setNextIterationCoefficient(double new_value) {
	next_iteration_coefficient = new_value;
      }
      /** 
       * テーブルの指手の正しさを確かめる
       *
       * ついでに実現確率のチェックもする
       * HashKey のconflict があるとtable から牽いた move が不正であることがある
       * conflict で turn の違いがあると isAlmostValidMove ではチェックできない
       * ことに注意
       */
      bool validTableMove(const NumEffectState& state,
			  const MoveLogProb& move, int limit) const
      {
	if ((limit < move.getLogProb()) || (! move.validMove()))
	  return false;
	if (move.getMove().isPass())
	  return false;		// TODO: この条件分岐は取れそうな気がする
	const bool valid
	  = ((move.getMove().player() != state.getTurn())
	     || state.isAlmostValidMove<false>(move.getMove()));
	if (! valid)
	{
	  // 本来ここに来てはいけない
	  recorder.recordInvalidMoveInTable(state, move, limit);
	  throw hash::HashCollision();
	}
	return valid;
      }

      void recordLowerBound(Player P,
			    SimpleHashRecord *record, int limit,
			    const SearchMove& best_move, int val) const
      {
	assert(limit >= 0);
	recorder.tableStoreLowerBound(P, best_move.moveLogProb(), val, limit);
	if (best_move.validMove())
	{
	  // 局面表の再利用をしている場合，best_move.record は null の場合あり
	  if (! (isWinValue(P, val) || isWinValue(alt(P), val)
		 || (val == drawValue()) || best_move.getMove().isPass()
		 || table->minimumRecordLimit() >= 0))
	  {
	    if (! best_move.record)
	      abort(best_move.getMove());
	    assert(best_move.record || abort(best_move.getMove()));
	  }
	  MoveLogProb store_move = best_move.moveLogProb();
	  store_move.setLogProbAtLeast(Probabilities::TableMove);
	  record->setLowerBound(P, limit, 
				SearchMove(store_move, best_move.record), val);
	}
	else
	{
	  record->setLowerBound(P, limit, best_move, val);
	}
      }
      void recordUpperBound(Player P,
			    SimpleHashRecord *record, int limit,
			    const SearchMove& best_move, int val) const
      {
	assert(limit >= 0);
	recorder.tableStoreUpperBound(P, best_move.moveLogProb(), val, limit);

	if (best_move.validMove())
	{
	  if (! (isWinValue(P, val) || isWinValue(alt(P), val)
		 || (val == drawValue()) || best_move.getMove().isPass()
		 || table->minimumRecordLimit() >= 0))
	    assert(best_move.record || abort(best_move.getMove()));
	  MoveLogProb store_move = best_move.moveLogProb();
	  store_move.setLogProbAtLeast(Probabilities::TableMove);
	  record->setUpperBound(P, limit, 
				SearchMove(store_move, best_move.record), val);
	}
	else
	{
	  record->setUpperBound(P, limit, best_move, val);
	}
      }
    private:
      void recordCheckmateResult(Player P, SimpleHashRecord *record,
				 int val, Move move) const
      {
	assert(isWinValue(P,val) || isWinValue(alt(P),val));
	const int limit = SearchTable::CheckmateSpecialDepth;
	const MoveLogProb best_move(move, 101);
	recorder.tableStoreLowerBound(P, best_move, val, limit);
	recorder.tableStoreUpperBound(P, best_move, val, limit);
	record->setAbsoluteValue(best_move.getMove(), val,
				 SearchTable::CheckmateSpecialDepth);
      }
    public:
      /** 詰将棋の見つけた勝 */
      void recordWinByCheckmate(Player P, SimpleHashRecord *record,
				Move check_move) const
      {
	assert(record);
	recordCheckmateResult(P, record, winByCheckmate(P), check_move);
      }
      /** 詰将棋の見つけた敗 */
      void recordLoseByCheckmate(Player P, SimpleHashRecord *record) const
      {
	assert(record);
	recordCheckmateResult(P, record, winByCheckmate(alt(P)), Move::INVALID());
      }

      using FixedEval::isWinValue;
      using FixedEval::winByCheckmate;
      using FixedEval::winByFoul;
      using FixedEval::winByLoop;
      using FixedEval::minusInfty;
      using FixedEval::drawValue;
    
    };
  } // namespace search
} // namespace osl


#endif /* _SEARCHBASE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
