/* simpleHashRecord.h
 */
#ifndef _SEARCH_SIMPLEHASHRECORD_H
#define _SEARCH_SIMPLEHASHRECORD_H

#include "osl/search/quiescenceRecord.h"
#include "osl/search/searchTable.h"
#include "osl/search/searchMoveSet.h"
#include "osl/search/searchMove.h"
#include "osl/search/threatmateState.h"
#include "osl/eval/evalTraits.h"
#include "osl/category/categoryFlags.h"
#include <cassert>

namespace osl
{
  namespace search
  {
    /**
     * SimpleHashTable の中に記録するエントリ
     */
    struct SimpleHashRecord
    {
      /** upperBound を記録したときのlimit */
      signed short upperLimit;
      /** lowerBound を記録したときのlimit */
      signed short lowerLimit;
      /** 手番のプレイヤからみた評価値の上限 */
      int upperBound;
      /** 手番のプレイヤからみた評価値の下限 */
      int lowerBound;
      /** 今までに詰将棋で探したノード数 */
      int checkmateNodes;
      SearchMove bestMove;
      /** 今までに生成した手，本当は評価値とセットで取り出せるようにしたい */
      SearchMoveSet moves;
      /** moves を作った時に使ったカテゴリ */
      category::CategoryFlags usedCategories;
      /** moves を更新したときのlimit */
      signed short limitOfMoves;
      unsigned short oracle_age;
      /** 取り合いで使うデータ */
      QuiescenceRecord qrecord;
      ThreatmateState threatmate;

      SimpleHashRecord() 
	: upperLimit(-1), lowerLimit(-1), checkmateNodes(0), limitOfMoves(-1),
	  oracle_age(0)
      {
      }
      bool hasUpperBound(int limit) const
      {
	return (upperLimit >= limit);
      }
      bool hasLowerBound(int limit) const
      {
	return (lowerLimit >= limit);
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
	return (p == BLACK) ? upperBound : lowerBound;
      }
      int absoluteLowerBound(Player p) const
      {
	return (p == BLACK) ? lowerBound : upperBound;
      }
    
      /** high fail するか */
      template <Player P>
      bool hasGreaterLowerBound(int limit, int threshold, int& val) const
      {
	if ((lowerLimit < limit)
	    || (EvalTraits<P>::betterThan(threshold, lowerBound)))
	  return false;
	val = lowerBound;
	return true;
      }
      /** low fail するか */
      template <Player P>
      bool hasLesserUpperBound(int limit, int threshold, int& val) const
      {
	if ((upperLimit < limit)
	    || (EvalTraits<P>::betterThan(upperBound, threshold)))
	  return false;
	val = upperBound;
	return true;
      }

      /**
       * 値を書き込む. 詰将棋や千日手対策を想定．
       */
      void setAbsoluteValue(Move best_move, int value, int limit)
      {
	lowerLimit = limit;
	lowerBound = value;
	upperLimit = limit;
	upperBound = value;
	bestMove = SearchMove(MoveLogProb(best_move, value));
      }

      /**
       * lowerBound の設定
       * 
       * limit が小さくても更新したい事はあるのだが，バグの疑いがあるので
       * 単純に深さで制御する．
       * mtdf で最初はたまたま F を更新したから 100 で読んだが
       * 次回は 500 で読んでより範囲が狭まっている場合など．
       */
      void setLowerBound(Player P, int limit, const SearchMove& best_move, 
			 int value)
      {
	assert((value % 2) == 0);
	assert(limit >= 0);
	if (limit < lowerLimit)
	  return;
	if (best_move.validMove()
	    && ((! this->bestMove.moveLogProb().validMove())
		|| (limit > lowerLimit)
		|| eval::betterThan(P, value, lowerBound)))
	{
	  this->bestMove= best_move;
	}
	lowerLimit = limit;
	lowerBound = value;
	if (hasUpperBound(0))
	  makeConsistent<true>(P);
      }

      void setUpperBound(Player P, int limit, const SearchMove& best_move, 
			 int value)
      {
	assert((value % 2) == 0);
	assert(limit >= 0);
	if (limit < upperLimit)
	  return;
	if (best_move.validMove()
	    && ((! this->bestMove.moveLogProb().validMove())
		|| (limit > upperLimit)
		|| eval::betterThan(P, upperBound, value)))
	{
	  this->bestMove= best_move;
	}
	upperLimit = limit;
	upperBound = value;
	if (hasLowerBound(0))
	  makeConsistent<false>(P);
      }

      /**
       * 上限と下限に矛盾があったら調整する
       *
       * 同じ深さだったら後から来た方を優先しないと，再々探索の結果を記録できない
       * @param PreferLowerBound 同じ深さだったら lower bound を優先する
       */
      template <bool PreferLowerBound>
      void makeConsistent(Player P)
      {
	assert(hasLowerBound(0) && hasUpperBound(0));
	if (! eval::betterThan(P, lowerBound, upperBound))
	  return;
	if ((upperLimit < lowerLimit)
	    || (PreferLowerBound && (upperLimit == lowerLimit)))
	{
	  upperBound = lowerBound;
	  assert((upperBound % 2) == 0);
	}
	else
	{
	  lowerBound = upperBound;
	  assert((lowerBound % 2) == 0);
	}
      }
    };
  } // namespace search

  using search::SimpleHashRecord;
} // namespace osl


#endif /* _SEARCH_SIMPLEHASHRECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
