/* dotAnalyzer.h
 */
#ifndef _DOTANALYZER_H
#define _DOTANALYZER_H

#include "osl/move.h"
#include "osl/search/analyzer/recordSet_.h"
#include <boost/scoped_ptr.hpp>
#include <iosfwd>

namespace osl
{
  namespace hash
  {
    class HashKey;
  }
  namespace search
  {
    class SimpleHashTable;
    namespace analyzer
    {
      class LogWriter;
      /**
       * 探索後のテーブルの分析.
       * dot (www.graphviz.org) 用.
       */
      class DotAnalyzer
      {
      protected:
	const SimpleHashTable& table;
	boost::scoped_ptr<LogWriter> writer;
	RecordSet dejavu;
      public:
	typedef hash::HashKey HashKey;

	DotAnalyzer(const SimpleHashTable&, std::ostream&);
	virtual ~DotAnalyzer();

	/**
	 * root から limit までの手をグラフ化
	 */
	virtual void analyze(const HashKey& root, int limit) = 0;
	virtual void analyzeQuiescence(const HashKey& root) = 0;
	/**
	 * 読むべき手の周辺を表示
	 */
	void analyzeSequence(const HashKey& root, int limit,
			     const Move *first, const Move *last);
      protected:
	/**
	 * writer を差し替える. 所有権は移転する
	 */
	void resetWriter(LogWriter *);
      };
      
    } // namespace analyzer
  } // namespace search
} // namespace osl

#endif /* _DOTANALYZER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
