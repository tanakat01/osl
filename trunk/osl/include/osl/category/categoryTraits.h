/* categoryTraits.h
 */
#ifndef _CATEGORYTRAITS_H
#define _CATEGORYTRAITS_H

#include "osl/loki.h"

namespace osl
{
  namespace category
  {
    struct CategoryEnv;
    template <class T> struct CategoryTraits
    {
      /** 
       * "このカテゴリが指し手を生成したら、以降のカテゴリは試す必要が
       * 無い" と言うときに真。王手回避，詰将棋など．
       * default は false
       */
      static const bool cutIfGenerate = false;
    };

    /** カテゴリの確率に関する種類 */
    enum ProbabilityType {
      /** 固定確率 */
      FIXED,
      /**
       * MoveVector を作ってから ProbTable.addProbability (と同じ
       * interface) で確率を付ける
       */
      STANDARD,
      /** 自力で確率を付ける */
      SPECIAL,
    };

    /**
     * Category の最小(もっとも指されやすい)確率を調べる
     */
    template <class Category> 
    struct MinProb
    {
    private:
      static int minProb(Int2Type<FIXED>)
      {
	return Category::fixedProb();
      }
#if 0
      // gcc 3.3.1 or higher
      template <int T>
      static int minProb(Int2Type<T>)
      {
	return Category::minProb();
      }
#else
      // gcc 3.2, atodekesu
      static int minProb(Int2Type<STANDARD>)
      {
	return Category::minProb();
      }
      static int minProb(Int2Type<SPECIAL>)
      {
	return Category::minProb();
      }
#endif
    public:
      static int minProb()
      {
	return minProb(Int2Type<Category::probType>());
      }
    };
    
  } // namespace category
} // namespace osl

#endif /* _CATEGORYTRAITS_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
