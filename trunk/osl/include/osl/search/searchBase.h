/* searchBase.h
 */
#ifndef _SEARCHBASE_H
#define _SEARCHBASE_H

#include "osl/search/searchEvalBase.h"
#include "osl/search/searchRecorder.h"
#include "osl/search/searchTable.h"
#include "osl/search/realizationProbability.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/search/searchWindow.h"
#include <cassert>
namespace osl
{
  namespace search
  {
    class SimpleHashTable;
    /**
     * MTDF と AlphaBeta に共通の
     * 小物のメソッドを定義
     */
    template<typename State, typename MoveGenerator, 
	     typename Table=SimpleHashTable, 
	     typename Recorder=NullRecorder,
	     typename Probabilities=RealizationProbability>
    struct SearchBase :
      protected SearchEvalBase<typename State::eval_t>
    {
      // types
      typedef SearchEvalBase<typename State::eval_t> base_t;
      typedef State state_t;
      typedef typename State::effect_state_t effect_state_t;
      typedef typename State::hash_state_t hash_state_t;
      typedef typename State::HashType HashKey;
    
      typedef MoveGenerator MoveGenerator_t; // 名前のつけ方どうする?
      typedef Probabilities Probabilities_t;
    protected:
      const Recorder& recorder;
      Table *table;		// acquaintance
    public:
      SearchBase(const Recorder& r, Table *t) 
	: recorder(r), table(t)
      {
	assert(table);
      }
      virtual ~SearchBase() {}
    
      /** 
       * テーブルの指手の正しさを確かめる
       *
       * ついでに実現確率のチェックもする
       * HashKey のconflict があるとtable から牽いた move が不正であることがある
       * conflict で turn の違いがあると isAlmostValidMove ではチェックできない
       * ことに注意
       */
      bool validTableMove(const State& state,
			  const MoveLogProb& bestMoveInTable, int limit) const
      {
	if ((limit < bestMoveInTable.getLogProb())
	    || (limit < Probabilities::tableMove)
	    || (! bestMoveInTable.validMove())
	    || (! bestMoveInTable.getMove()))
	  return false;
	const bool valid = 
	  state.template isAlmostValidMove<false>(bestMoveInTable.getMove());
	if (! valid)
	  recorder.recordInvalidMoveInTable(bestMoveInTable, limit);
	return valid;
      }

      /** 
       * Record とWindow を比べて cut できるかどうかを判定する
       *
       * @return cut できるかどうか
       * @param val cut 出来る場合は upper/lower bound が入る
       * @param bestMoveExtension 真の場合 window を越えていても
       *   詰でないと cut しない．一度同じ深さで探索した手を，
       *   これから読む手の確率を高くとることで延長する時に使用するため
       */
      bool isOutOfWindow(Player P, const SimpleHashRecord& record, int limit, 
			 NullWindow w, int& val, bool bestMoveExtension) const
      {
	int tableVal;
	if (record.hasGreaterLowerBound(P, limit, w.beta(), tableVal))
	{
	  assert(eval_t::isEvalValueConsistent(tableVal));
	  recorder.tableHitLowerBound(P, tableVal, w.beta(), limit);
	  if ((! bestMoveExtension)
	      || isWinValue(P, tableVal))
	  {
	    val = tableVal;
	    return true;
	  }
	} 
	if (record.hasLesserUpperBound(P, limit, w.alpha(), tableVal))
	{
	  assert(eval_t::isEvalValueConsistent(tableVal));
	  recorder.tableHitUpperBound(P, tableVal, w.alpha(), limit);
	  if ((! bestMoveExtension)
	      || isWinValue(alt(P), tableVal))
	  {
	    val = tableVal;
	    return true;
	  }
	}
	return false;
      }
      /**
       * NullWindow の場合と違って window を狭く出来ることがある．
       * bestMoveExtension は気にしない．(インターフェースミスマッチなのでいつか解決)
       */
      bool isOutOfWindow(Player P, const SimpleHashRecord& record, int limit, 
			 AlphaBetaWindow& w, int& val, bool) const
      {
	int tableVal;
	if (record.hasGreaterLowerBound(P, limit, w.alpha(), tableVal))
	{
	  assert(eval_t::isEvalValueConsistent(tableVal));
	  w.alpha() = tableVal;
	  if (notLessThan(P, tableVal, w.beta()))
	  {
	    recorder.tableHitLowerBound(P, tableVal, w.beta(), limit);
	    val = tableVal;
	    return true;
	  }
	} 
	if (record.hasLesserUpperBound(P, limit, w.beta(), tableVal))
	{
	  assert(eval_t::isEvalValueConsistent(tableVal));
	  w.beta() = tableVal;
	  if (notLessThan(P, w.alpha(), tableVal))
	  {
	    recorder.tableHitUpperBound(P, tableVal, w.alpha(), limit);
	    val = tableVal;
	    return true;
	  }
	}
	return false;
      }

      /** 新インターフェース */
      void recordLowerBound(Player P,
			    SimpleHashRecord *record, int limit,
			    const MoveLogProb& bestMove, int val) const
      {
	recorder.tableStoreLowerBound(P, bestMove, val, limit);
	MoveLogProb storeMove = bestMove;
	storeMove.setLogProbAtLeast(Probabilities::tableMove);
	record->setLowerBound(P, limit, storeMove, val);
      }
      void recordUpperBound(Player P,
			    SimpleHashRecord *record, int limit,
			    const MoveLogProb& bestMove, int val) const
      {
	recorder.tableStoreUpperBound(P, bestMove, val, limit);
	MoveLogProb storeMove = bestMove;
	storeMove.setLogProbAtLeast(Probabilities::tableMove);
	record->setUpperBound(P, limit, storeMove, val);
      }
    private:
      void recordCheckMateResult(Player P, SimpleHashRecord *record,
				 int val, Move move) const
      {
	assert(isWinValue(P,val) || isWinValue(alt(P),val));
	const int limit = SearchTable::CheckMateSpecialDepth;
	const MoveLogProb bestMove(move, 100);
	recorder.tableStoreLowerBound(P, bestMove, val, limit);
	record->setLowerBound(P, limit, bestMove, val);
	recorder.tableStoreUpperBound(P, bestMove, val, limit);
	record->setUpperBound(P, limit, bestMove, val);
      }
    public:
      /** 詰将棋の見つけた勝 */
      void recordWinByCheckMate(Player P, SimpleHashRecord *record,
				Move checkMove) const
      {
	assert(record);
	recordCheckMateResult(P, record, winValue(P), checkMove);
      }
      /** 詰将棋の見つけた敗 */
      void recordLoseByCheckMate(Player P, SimpleHashRecord *record) const
      {
	assert(record);
	recordCheckMateResult(P, record, winValue(alt(P)),
			      MOVE_INVALID);
      }
      // TODO: NullWindowSearch に移動
      void recordToTable(Player P,
			 SimpleHashRecord *record, int limit, NullWindow w,
			 const MoveLogProb& bestMove, int val) const
      {
	assert(record);
	MoveLogProb storeMove = bestMove;
	storeMove.setLogProbAtLeast(Probabilities::tableMove);
	if (betterThan(P, val, w.alpha()))
	{
	  recordLowerBound(P, record, limit, bestMove, val);
	}
	else
	{
	  recordUpperBound(P, record, limit, bestMove, val);
	}
      }
      // TODO: AlphaBeta に移動
      void recordToTable(Player P, SimpleHashRecord *record, int limit, 
			 const AlphaBetaWindow& w,
			 const MoveLogProb& bestMove, int val) const
      {
	assert(record);
	MoveLogProb storeMove = bestMove;
	storeMove.setLogProbAtLeast(Probabilities::tableMove);
	if (isWinValue(P,val) || isWinValue(alt(P),val))
	{
	  recorder.tableStoreUpperBound(P, bestMove, val, limit);
	  record->setUpperBound(P, limit, storeMove, val);
	  recorder.tableStoreLowerBound(P, bestMove, val, limit);
	  record->setLowerBound(P, limit, storeMove, val);
	}
	else if (betterThan(P, w.alpha(), val))
	{
	  recorder.tableStoreUpperBound(P, bestMove, val, limit);
	  record->setUpperBound(P, limit, storeMove, val);
	}
	else if (betterThan(P, w.beta(), val))
	{
	  recorder.tableStoreUpperBound(P, bestMove, val, limit);
	  record->setUpperBound(P, limit, storeMove, val);
	  recorder.tableStoreLowerBound(P, bestMove, val, limit);
	  record->setLowerBound(P, limit, storeMove, val);
	}
	else
	{
	  recorder.tableStoreLowerBound(P, bestMove, val, limit);
	  record->setLowerBound(P, limit, storeMove, val);
	}
      }

      using base_t::isWinValue;
      using base_t::winValue;
      using base_t::delta;
      using base_t::minusInfty;
    
    };
  } // namespace search
} // namespace osl


#endif /* _SEARCHBASE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
