/* dotAnalyzerAll.h
 */
#ifndef _DOTANALYZERALL_H
#define _DOTANALYZERALL_H

#include "osl/search/analyzer/dotAnalyzer.h"

namespace osl
{
  class MoveLogProb;
  namespace search
  {
    class SimpleHashRecord;
    namespace analyzer
    {
      /**
       * 探索後のテーブルの分析.
       * limit 以内の全ての手を出力
       */
      class DotAnalyzerAll : public DotAnalyzer
      {
      public:
	DotAnalyzerAll(const SimpleHashTable&, std::ostream&);
	~DotAnalyzerAll();

	void analyze(const HashKey& root, int limit) const;
	void analyzeQuiescence(const HashKey& root) const;
	void analyze(const HashKey& root, int limit,
		     const Move *first, const Move *last) const;
      private:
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
      };
    } // namespace analyzer
  } // namespace search
} // namespace osl


#endif /* _DOTANALYZERALL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
