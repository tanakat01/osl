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
      protected:
	const SimpleHashTable& table;
	/**
	 * 既に書いたノードを保存
	 * CAVEAT: from, と to を両方書くと from -> to のエッジも書かない
	 */
	boost::scoped_ptr<RecordSet> written;
	std::ostream & os;
      public:
	DotAnalyzer(const SimpleHashTable&, std::ostream&);
	virtual ~DotAnalyzer();

	/**
	 * root から limit までの手をグラフ化
	 */
	virtual void analyze(const HashKey& root, int limit) const = 0;
	virtual void analyzeQuiescence(const HashKey& root) const = 0;
	/**
	 * 読むべき手の周辺を表示
	 */
	virtual void analyze(const HashKey& root, int limit,
			     const Move *first, const Move *last) const = 0;
      protected:
	void showNode(bool blackTurn, const SimpleHashRecord *record, 
		      int limit, const char *color=0) const;
	void showNodeQuiescence(bool blackTurn, 
				const SimpleHashRecord *record, 
				int limit, const char *color=0) const;
	void showArc(const SimpleHashRecord *from,
		     const SimpleHashRecord *to,
		     const MoveLogProb& move, const char *color=0) const;
      };
      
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

      /**
       * 探索後のテーブルの分析.
       * limit 以内の手でroot の値を決めるのに必要な手だけを出力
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

#endif /* _DOTANALYZER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
