/* categoryTraits.h
 */
#ifndef _CATEGORYTRAITS_H
#define _CATEGORYTRAITS_H

#include "osl/category/probTable.h"
#include "osl/misc/loki.h"
#include "osl/move.h"

namespace osl
{
  namespace category
  {
    struct CategoryTraits
    {
      static const size_t maxProb() { return 2000; }
    };
    
    
    struct CategoryEnv;

    /**
     * 継承によりカテゴリの default 値/実装を与える設計
     * 
     * 但し速度を考えて virtual は使用しない
     */
    struct CategoryRoot
    {
      /** 
       * "このカテゴリが指し手を生成したら、以降のカテゴリは試す必要が
       * 無い" と言うときに真.
       * 王手回避，詰将棋など．default は false
       */
      static const bool IsKingEscape = false;
      /** 
       * 先に使うカテゴリに当てはまっていたら使わない.
       * PtypePosition のみ真
       */
      static const bool FirstMatchOnly = false;
      /** 
       * 送り金補正.
       */
      static const bool AdjustSendOff = false;
      /**
       * Classify のsub class であることを示す
       * 真の場合、analyzer::ProbOfEachCategory が中を詳しくみる 
       */
      static const bool IsClassifier = false;
    };
    
    /** カテゴリの確率に関する種類 */
    enum ProbabilityType {
      /** 固定確率 */
      FIXED,
      /**
       * 取り返し値の表 (PiceValueTable) と同じ表を使用する
       */
      STANDARD_TABLE,
      /**
       * 独自の表を使用する
       * MoveVector を経由せずにいきなり MoveLogProbVector を作る方が効率がよいもの
       */
      TABLE,
      /** 自力で確率を付ける */
      SPECIAL,
    };

    struct FixedProbabilityCategory : public CategoryRoot
    {
      static const ProbabilityType probType = FIXED;
      static int getIndex(const CategoryEnv&, Move, int)
      {
	return 0;
      }
      static int indexMax() { return 1; }
    };
    struct StandardProbabilityCategory : public CategoryRoot
    {
      static const ProbabilityType probType = STANDARD_TABLE;
      static int getIndex(const CategoryEnv&, Move, int pieceValue)
      {
	return PieceValueTable::getIndex(pieceValue);
      }
      static int indexMax() { return PieceValueTable::indexMax(); }
    };
    struct TableProbabilityCategory : public CategoryRoot
    {
      static const ProbabilityType probType = TABLE;
      // 以下を子クラスで定義
      // static int getIndex(const CategoryEnv&, Move, int pieceValue);
    };
    struct SpecialProbabilityCategory : public CategoryRoot
    {
      static const ProbabilityType probType = SPECIAL;
    };
    
    /**
     * Category の最小(もっとも指されやすい)確率を調べる
     */
    template <class Category> 
    struct MinProb
    {
    private:
      static int minProb(Int2Type<true>)
      {
	return Category::probTable.minProb();
      }
      static int minProb(Int2Type<false>)
      {
	return Category::minProb();
      }
    public:
      static int minProb()
      {
	return minProb(Int2Type<Category::probType!=SPECIAL>());
      }
    };
    
  } // namespace category
} // namespace osl

#endif /* _CATEGORYTRAITS_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
