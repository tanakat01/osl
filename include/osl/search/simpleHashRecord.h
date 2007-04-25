/* simpleHashRecord.h
 */
#ifndef _SEARCH_SIMPLEHASHRECORD_H
#define _SEARCH_SIMPLEHASHRECORD_H

#include "osl/search/quiescenceRecord.h"
#include "osl/search/searchTable.h"
#include "osl/search/searchMoveSet.h"
#include "osl/search/searchMove.h"
#include "osl/checkmate/oracleAges.h"
#include "osl/eval/evalTraits.h"
#include "osl/category/categoryFlags.h"
#ifdef OSL_SMP
#  include "osl/misc/lightMutex.h"
#endif
#include <cassert>

namespace osl
{
  namespace search
  {
    /**
     * SimpleHashRecord のデータのうちlock, public なデータ以外
     */
    struct SimpleHashRecordBase
    {
      signed short upper_limit;
      signed short lower_limit;
      int upper_bound;
      int lower_bound;
      SearchMove best_move;
      /** 今までに生成した手 */
      SearchMoveSet move_cache;
      /** CAVEAT: 32bit では 100万局面/秒で1時間ちょっと考えると溢れる */
      unsigned int search_nodes;
      /** moves を作った時に使ったカテゴリ */
      category::CategoryFlags used_categories;
      /** moves を更新したときのlimit */
      signed short limit_of_moves;
      SimpleHashRecordBase()
	: upper_limit(-1), lower_limit(-1), search_nodes(0), limit_of_moves(-1)
      {
      }
    };
    /**
     * SimpleHashTable の中に記録するエントリ
     */
    class SimpleHashRecord : private SimpleHashRecordBase
    {
#ifdef OSL_SMP
      typedef osl::misc::LightMutex Mutex;
      mutable Mutex mutex;
#endif
    public:
      /** 取り合いで使うデータ */
      QuiescenceRecord qrecord;
      bool is_king_in_check;

      SimpleHashRecord() : is_king_in_check(false)
      {
      }
      /**
       * copy constructor: copy everything except for mutex
       */
      SimpleHashRecord(const SimpleHashRecord& src)
	: SimpleHashRecordBase(src), qrecord(src.qrecord), 
	  is_king_in_check(src.is_king_in_check)
      {
      }
      SimpleHashRecord& operator=(const SimpleHashRecord& src)
      {
	if (this == &src)
	  return *this;
	
	SimpleHashRecordBase::operator=(src);
	qrecord = src.qrecord;
	is_king_in_check = src.is_king_in_check;
	return *this;
      }
      void addNodeCount(size_t diff)
      {
	search_nodes += diff;
      }
      void setSumNodeCountOfChildren();
      size_t sumOfNodeCountOfChildren() const;
      category::CategoryFlags& prepareGenerate(int new_limit, int margin)
      {
#ifdef OSL_SMP
	Mutex::scoped_lock lk(mutex);
#endif
	if (limit_of_moves + margin < new_limit)
	{
	  used_categories.clear();
	  limit_of_moves = new_limit;
	}
	return used_categories;
      }

      /**
       * 値を書き込む. 詰将棋や千日手対策を想定．
       */
      void setAbsoluteValue(Move best_move, int value, int limit)
      {
#ifdef OSL_SMP
	Mutex::scoped_lock lk(mutex);
#endif
	lower_limit = limit;
	lower_bound = value;
	upper_limit = limit;
	upper_bound = value;
	this->best_move = SearchMove(MoveLogProb(best_move, value));
      }
      void setBestMove(SearchMove m) 
      {
	// 普通の更新はsetLowerBoundで。
#ifdef OSL_SMP
	Mutex::scoped_lock lk(mutex);
	if (best_move.validMove() && ! m.record)
	  return;
#else
	assert(! best_move.validMove()
	       || (best_move.getMove() == m.getMove() && m.record));
#endif
	best_move = m;
      }
      void setAbsoluteValue(MoveLogProb best_move, int value, int limit)
      {
#ifdef OSL_SMP
	Mutex::scoped_lock lk(mutex);
#endif
	lower_limit = limit;
	lower_bound = value;
	upper_limit = limit;
	upper_bound = value;
	this->best_move = SearchMove(best_move);
      }

      /**
       * lowerBound の設定.
       * - 深さ優先
       * - 同じ深さなら良い値優先
       */
      void setLowerBound(Player P, int limit, const SearchMove& best_move, 
			 int value)
      {
#ifdef OSL_SMP
	Mutex::scoped_lock lk(mutex);
#endif
	assert((value % 2) == 0);
	assert(limit >= 0);
	if (limit < lower_limit)
	  return;
	if (best_move.validMove()
	    && ((! this->best_move.moveLogProb().validMove())
		|| (limit > lower_limit)
		|| eval::betterThan(P, value, lower_bound)))
	{
	  this->best_move= best_move;
	}
	lower_limit = limit;
	lower_bound = value;
	if (hasUpperBound(0))
	  makeConsistent<true>(P);
      }

      /**
       * upperBound の設定.
       * - 深さ優先
       * - 同じ深さなら悪い値優先
       */
      void setUpperBound(Player P, int limit, const SearchMove& best_move, 
			 int value)
      {
#ifdef OSL_SMP
	Mutex::scoped_lock lk(mutex);
#endif
	assert((value % 2) == 0);
	assert(limit >= 0);
	if (limit < upper_limit)
	  return;
	if (best_move.validMove()
	    && (! this->best_move.moveLogProb().validMove()))
	{
	  // best move はupper boundでは基本的には更新しない
	  this->best_move= best_move;
	}
	upper_limit = limit;
	upper_bound = value;
	if (hasLowerBound(0))
	  makeConsistent<false>(P);
      }
    private:
      /**
       * 上限と下限に矛盾があったら調整する.
       * 同じ深さだったら後から来た方を優先しないと，再々探索の結果を記録できない
       * @param PreferLowerBound 同じ深さだったら lower bound を優先する
       */
      template <bool PreferLowerBound>
      void makeConsistent(Player P)
      {
	assert(hasLowerBound(0) && hasUpperBound(0));
	if (! eval::betterThan(P, lower_bound, upper_bound))
	  return;
	if ((upper_limit < lower_limit)
	    || (PreferLowerBound && (upper_limit == lower_limit)))
	{
	  upper_bound = lower_bound;
	  assert((upper_bound % 2) == 0);
	}
	else
	{
	  lower_bound = upper_bound;
	  assert((lower_bound % 2) == 0);
	}
      }
    public:
      /** upperBound を記録したときのlimit */
      int upperLimit() const { return upper_limit; }
      /** 手番のプレイヤからみた評価値の上限 */
      int upperBound() const { return upper_bound; }
      /** lowerBound を記録したときのlimit */
      int lowerLimit() const { return lower_limit; }
      /** 手番のプレイヤからみた評価値の下限 */
      int lowerBound() const { return lower_bound; }
      /** 今までに詰将棋で探したノード数 */
      int checkmateNodes() const { return qrecord.checkmate_nodes; }
      int threatmateNodes() const { return qrecord.threatmate_nodes; }
      const SearchMove bestMove() const { 
#ifdef OSL_SMP
	Mutex::scoped_lock lk(mutex);
#endif
	return best_move; 
      }
      SearchMoveSet& moves() { return move_cache; }
      const SearchMoveSet& moves() const { return move_cache; }

      bool hasUpperBound(int limit) const
      {
	return (upperLimit() >= limit);
      }
      bool hasLowerBound(int limit) const
      {
	return (lowerLimit() >= limit);
      }
      bool hasAbsoluteUpperBound(Player p, int limit) const
      {
	return (p == BLACK) ? hasUpperBound(limit) : hasLowerBound(limit);
      }
      bool hasAbsoluteLowerBound(Player p, int limit) const
      {
	return (p == BLACK) ? hasLowerBound(limit) : hasUpperBound(limit);
      }
      int absoluteUpperBound(Player p) const
      {
	return (p == BLACK) ? upperBound() : lowerBound();
      }
      int absoluteLowerBound(Player p) const
      {
	return (p == BLACK) ? lowerBound() : upperBound();
      }
      void resetValue()
      {
#ifdef OSL_SMP
	Mutex::scoped_lock lk(mutex);
#endif
	lower_limit = -1;
	upper_limit = -1;
      }
      /** high fail するか */
      template <Player P>
      bool hasGreaterLowerBound(int limit, int threshold, int& val) const
      {
#ifdef OSL_SMP
	Mutex::scoped_lock lk(mutex);
#endif
	if ((lowerLimit() < limit)
	    || (EvalTraits<P>::betterThan(threshold, lowerBound())))
	  return false;
	val = lowerBound();
	return true;
      }
      /** low fail するか */
      template <Player P>
      bool hasLesserUpperBound(int limit, int threshold, int& val) const
      {
#ifdef OSL_SMP
	Mutex::scoped_lock lk(mutex);
#endif
	if ((upperLimit() < limit)
	    || (EvalTraits<P>::betterThan(upperBound(), threshold)))
	  return false;
	val = upperBound();
	return true;
      }

      const DualThreatmateState& threatmate() const { return qrecord.threatmate; }
      DualThreatmateState& threatmate() { return qrecord.threatmate; }

      void dump(std::ostream&) const;

      /** SimpleHashTable::migrate で利用 */
      void copyFrom(const SimpleHashRecord&);
      /** SimpleHashTable::migrate で利用 */
      void fixBestMove();

      size_t nodeCount() const { return search_nodes; }
      double nodeRatio(Move) const;
      void dumpNodeCount(std::ostream& os, size_t) const;
    };
  } // namespace search

  using search::SimpleHashRecord;
} // namespace osl


#endif /* _SEARCH_SIMPLEHASHRECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
