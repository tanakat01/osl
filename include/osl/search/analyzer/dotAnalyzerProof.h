/* dotAnalyzerProof.h
 */
#ifndef _DOTANALYZERPROOF_H
#define _DOTANALYZERPROOF_H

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
       * limit 以内の手でroot の値を決めるのに必要な手だけを出力
       *
       * root ノード: 最善手とその他でわける
       * 最善手 lower limit があるはずなので，その証明木
       * その他 upper limit があるはずなので，その証明木
       *
       */
      class DotAnalyzerProof : public DotAnalyzer
      {
      public:
	DotAnalyzerProof(const SimpleHashTable&, std::ostream&);
	~DotAnalyzerProof();

	void analyze(const HashKey& root, int limit) const;
	void analyzeQuiescence(const HashKey& root) const;
	void analyze(const HashKey& root, int limit,
		     const Move *first, const Move *last) const;
      private:
	/**
	 * 下限が bound 以上である証明木を描く.
	 * 下限は数値としてのもので，手番を考慮していないので注意.
	 */
	void absoluteLowerBound(int bound, const HashKey& key, int limit,
				const SimpleHashRecord *from, 
				const MoveLogProb& move) const;
	/**
	 * 上限が bound 以下である証明木を描く.
	 * 上限は数値としてのもので，手番を考慮していないので注意.
	 */
	void absoluteUpperBound(int bound, const HashKey& key, int limit,
				const SimpleHashRecord *from, 
				const MoveLogProb& move) const;
	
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


#endif /* _DOTANALYZERPROOF_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
