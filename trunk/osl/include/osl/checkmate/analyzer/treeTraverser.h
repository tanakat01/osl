/* treeTraverser.h
 */
#ifndef _CHECK_TREETRAVERSER_H
#define _CHECK_TREETRAVERSER_H

#include "osl/checkmate/analyzer/treeWriter.h"
#include "osl/checkmate/analyzer/recordSet.h"
#include "osl/checkmate/checkStack.h"
namespace osl
{
  class PathEncoding;
  namespace checkmate
  {
    class CheckHashRecord;
    class CheckMoveList;
    class TwinList;
    struct CorruptCheckTable;
    namespace analyzer
    {
      class TreeWriter;
      class TreeTraverser
      {
      protected:
	TreeWriter& writer;
	RecordSet visited;
	CheckStack analyzerStack;
	unsigned int leaves;
	/**
	 * @see CheckTableAnalyzer::proofTreeSize
	 */
	unsigned int fake;
	bool count_fakes;
      public:
	explicit TreeTraverser(TreeWriter&);

	const RecordSet& getVisited() const { return visited; }
	unsigned int getLeaves() const { return leaves; }
	unsigned int getFake() const { return fake; }

	void traverseOrNode(Move lastMove, const CheckHashRecord *record,
			    const PathEncoding& path, bool count_fakes);
	void traverseAndNode(Move, const CheckHashRecord *record,
			     const PathEncoding& path, bool count_fakes);

	bool findLoopToStackByTwins(const TwinList& l) const;
	bool findLoopToStackByStack(const TwinList& l) const;
	bool findLoopToStack(const TwinList& l) const;
      protected:
	virtual ~TreeTraverser();
	virtual void orNode(Move m, const CheckHashRecord *record, const HashKey& key, 
			    const PathEncoding& path)=0;
	virtual void andNode(Move, const CheckHashRecord *record, const HashKey& key, 
			     const PathEncoding& path)=0;
      };
    } // namespace analyzer
  } // namespace checkmate
} // namespace osl


#endif /* _CHECK_TREETRAVERSER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
