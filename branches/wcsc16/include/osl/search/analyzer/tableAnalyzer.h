/* tableAnalyzer.h
 */
#ifndef _TABLE_ANALYZER_H
#define _TABLE_ANALYZER_H

#include "osl/hash/hashKey.h"
#include <iosfwd>

namespace osl
{
  namespace search
  {
    class SimpleHashTable;
    class SimpleHashRecord;
    class SearchMoveList;
    namespace analyzer
    {
      /**
       * 探索後のテーブルの分析.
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
	 * 表を調べて与えられた局面の上位の候補手を調べる.
	 * 探索の root 局面 (best move が決まっている場合) 用
	 *
	 * - 最善の一手は，+L (= 全て-U)
	 * - それ以外の手には，+U (= 一つ-L)
	 *
	 * があることを確認
	 */
	void examineTopLevel(const HashKey& key, int num_print_moves) const;
	/**
	 * 表を調べて与えられた局面の上位の候補手を調べる.
	 * 探索の root 局面から best move を指した後用
	 *
	 * 全て手に +U があることを確認
	 */
	void examineUpperBounds(const HashKey& key, int num_print_moves) const;

	static void makeBestMoveList(const SimpleHashRecord *, SearchMoveList&,
				     int max);
      };
    } // namespace analyzer
  } // namespace search
  using search::analyzer::TableAnalyzer;
} // namespace osl

#endif /* _TABLE_ANALYZER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
