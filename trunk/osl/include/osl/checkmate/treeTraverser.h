/* treeTraverser.h
 */
#ifndef _CHECK_TREETRAVERSER_H
#define _CHECK_TREETRAVERSER_H

#include "osl/checkmate/recordSet.h"
#include "osl/checkmate/checkStack.h"
#include "osl/checkmate/treeWriter.h"
namespace osl
{
  class PathEncoding;
  namespace checkmate
  {
    class TreeWriter;
    class CheckHashRecord;
    class CheckMoveList;

    struct CorruptCheckTable;
    class TreeTraverser
    {
      TreeWriter& writer;
      RecordSet visited;
      CheckStack checkAnalyzeStack;
      bool isProof;
      /** root から呼んでいない場合，isVisitedの判定ができないことがある*/
      bool isPartialStack;
    public:
      TreeTraverser(TreeWriter&, bool isProof, bool isPartialStack=false);
      ~TreeTraverser();

      void orNode(Move lastMove, const CheckHashRecord *record,
		  const PathEncoding& path);
      void andNode(Move, const CheckHashRecord *record,
		   const PathEncoding& path);
      const RecordSet& getVisited() const { return visited; }
    private:      
      bool traverseAndNodeList(const CheckHashRecord *record, const HashKey& key, 
			       const PathEncoding& path, const CheckMoveList& l);
      void traverseOrNode(Move m, const CheckHashRecord *record, const HashKey& key, 
			  const PathEncoding& path);
      void traverseOrNodeList(const CheckHashRecord *record, const HashKey& key, 
			      const PathEncoding& path, const CheckMoveList& l);
      void traverseAndNode(Move, const CheckHashRecord *record, const HashKey& key, 
			   const PathEncoding& path);
    };
  } // namespace checkmate
} // namespace osl


#endif /* _CHECK_TREETRAVERSER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
