/* dotAnalyzer.h
 */
#ifndef _DOTANALYZER_H
#define _DOTANALYZER_H

#include "osl/move.h"
#include <iosfwd>

namespace osl
{
  class HashKey;
  class MoveLogProb;
  namespace search
  {
    class SimpleHashTable;
    class SimpleHashRecord;

    namespace analyzer
    {
      /**
       * 探索後のテーブルの分析.
       * dot (www.graphviz.org) 用.
       */
      class DotAnalyzer
      {
	const SimpleHashTable& table;
	std::ostream & os;
      public:
	DotAnalyzer(const SimpleHashTable&, std::ostream&);
	~DotAnalyzer();

	/**
	 * root から limit までの手をグラフ化
	 */
	void analyze(const HashKey& root, int limit=100) const;
	/**
	 * 読むべき手の周辺を表示
	 */
	void analyze(const HashKey& root, int limit,
		     const Move *first, const Move *last) const;
	void visit(const HashKey&, int limit,
		   const SimpleHashRecord *from, 
		   const MoveLogProb& move) const;
	void showNode(bool blackTurn, const SimpleHashRecord *record, 
		      int limit, const char *color=0) const;
	void showArc(const SimpleHashRecord *from,
		     const SimpleHashRecord *to,
		     const MoveLogProb& move, const char *color=0) const;
      };
    } // namespace analyzer
  } // namespace search
} // namespace osl

#endif /* _DOTANALYZER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
