/* tableAnalyzer.h
 */
#ifndef _TABLE_HANALYZER_H
#define _TABLE_HANALYZER_H

#include "osl/hashEffectState.h"
#include <iosfwd>

namespace osl
{
  namespace search
  {
    class SimpleHashTable;
    /**
     * 探索後のテーブルの分析
     *
     * 着手した人を +, 相手を -, lower bound を L, upper bound を U で表記する
     *
     * 一般的に 
     * - +L が定まっている局面は，
     *   相手のすべての手を(指した後の局面)に -U がある
     * - +U が定まっている局面は，
     *   相手の少なくとも一つの手に -L がある
     */
    class TableAnalyzer
    {
      const SimpleHashTable& table;
      std::ostream & os;
    public:
      TableAnalyzer(const SimpleHashTable&, std::ostream&);
      ~TableAnalyzer();
    
      /**
       * 表を調べて与えられた局面の上位の候補手を調べる
       * 探索の root 局面 (best move が決まっている場合) 用
       *
       * - 最善の一手は，+L (= -U)
       * - それ以外の手には，+U (= -L)
       *
       * があることを確認
       */
      void examineTopLevel(HashEffectState& state, int numBestMoves) const;
      /**
       * 表を調べて与えられた局面の上位の候補手を調べる
       * 探索の root 局面から best move を指した後用
       *
       * 全て手に +U があることを確認
       */
      void examineUpperBounds(HashEffectState& state, int numBestMoves) const;
    };
  } // namespace search
  using search::TableAnalyzer;
} // namespace osl

#endif /* _TABLE_HANALYZER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
