/* dotAnalyzer.h
 */
#ifndef _DOTANALYZER_H
#define _DOTANALYZER_H

#include "osl/move.h"
#include <boost/scoped_ptr.hpp>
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
      class RecordSet;
      /**
       * 探索後のテーブルの分析.
       * dot (www.graphviz.org) 用.
       */
      class DotAnalyzer
      {
	const SimpleHashTable& table;
	/**
	 * 既に書いたノードを保存
	 * CAVEAT: from, と to を両方書くと from -> to のエッジも書かない
	 */
	boost::scoped_ptr<RecordSet> written;
	std::ostream & os;
      public:
	DotAnalyzer(const SimpleHashTable&, std::ostream&);
	~DotAnalyzer();

	/**
	 * root から limit までの手をグラフ化
	 */
	void analyze(const HashKey& root, int limit=100) const;
	void analyzeQuiescence(const HashKey& root) const;
	/**
	 * 読むべき手の周辺を表示
	 */
	void analyze(const HashKey& root, int limit,
		     const Move *first, const Move *last) const;
	/**
	 * 通常探索のノードを訪問
	 */
	void visit(const HashKey&, int limit,
		   const SimpleHashRecord *from, 
		   const MoveLogProb& move) const;
	/**
	 * 静止探索のノードを訪問
	 */
	void visitQuiescence(const HashKey&, int moveId,
			     const SimpleHashRecord *from, 
			     Move move) const;
	void showNode(bool blackTurn, const SimpleHashRecord *record, 
		      int limit, const char *color=0) const;
	void showNodeQuiescence(bool blackTurn, 
				const SimpleHashRecord *record, 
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
