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
#include "osl/search/validMove.h"
#include "osl/hash/hashCollision.h"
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
    template<typename State, typename MoveGenerator, 
	     typename Table=SimpleHashTable, 
	     typename Recorder=NullRecorder,
	     typename Probabilities=RealizationProbability>
    struct SearchBase :
      protected SearchEvalBase<typename State::eval_t>
    {
      // types
      typedef typename State::eval_t eval_t;
      typedef SearchEvalBase<eval_t> base_t;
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
			  const MoveLogProb& moveInTable, int limit) const
      {
	if ((limit < moveInTable.getLogProb())
	    || (! moveInTable.validMove()))
	  return false;
	if (moveInTable.getMove().isPass())
	  return false;		// TODO: この条件分岐は取れそうな気がする
	const bool valid = ValidMove::isValid(state, moveInTable.getMove());
	if (! valid)
	{
	  // 本来ここに来てはいけない
	  recorder.recordInvalidMoveInTable(moveInTable, limit);
	  throw hash::HashCollision();
	}
	return valid;
      }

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
      void recordCheckmateResult(Player P, SimpleHashRecord *record,
				 int val, Move move) const
      {
	assert(isWinValue(P,val) || isWinValue(alt(P),val));
	const int limit = SearchTable::CheckmateSpecialDepth;
	const MoveLogProb bestMove(move, 100);
	recorder.tableStoreLowerBound(P, bestMove, val, limit);
	record->setLowerBound(P, limit, bestMove, val);
	recorder.tableStoreUpperBound(P, bestMove, val, limit);
	record->setUpperBound(P, limit, bestMove, val);
      }
    public:
      /** 詰将棋の見つけた勝 */
      void recordWinByCheckmate(Player P, SimpleHashRecord *record,
				Move checkMove) const
      {
	assert(record);
	recordCheckmateResult(P, record, winValue(P), checkMove);
      }
      /** 詰将棋の見つけた敗 */
      void recordLoseByCheckmate(Player P, SimpleHashRecord *record) const
      {
	assert(record);
	recordCheckmateResult(P, record, winValue(alt(P)),
			      Move::PASS());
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
