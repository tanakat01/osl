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
    protected:
      TreeWriter& writer;
      RecordSet visited;
      CheckStack analyzerStack;
      unsigned int leaves;
    public:
      explicit TreeTraverser(TreeWriter&);

      const RecordSet& getVisited() const { return visited; }
      unsigned int getLeaves() const { return leaves; }

      void traverseOrNode(Move lastMove, const CheckHashRecord *record,
		  const PathEncoding& path);
      void traverseAndNode(Move, const CheckHashRecord *record,
		   const PathEncoding& path);
    protected:
      virtual ~TreeTraverser();
      virtual void orNode(Move m, const CheckHashRecord *record, const HashKey& key, 
			  const PathEncoding& path)=0;
      virtual void andNode(Move, const CheckHashRecord *record, const HashKey& key, 
			   const PathEncoding& path)=0;
    };

    /**
     * proof tree を検証
     */
    class ProofTreeTraverser : public TreeTraverser
    {
    public:
      ProofTreeTraverser(TreeWriter&);
      ~ProofTreeTraverser();
    protected:      
      void orNode(Move m, const CheckHashRecord *record, const HashKey& key, 
		  const PathEncoding& path);
      void andNode(Move, const CheckHashRecord *record, const HashKey& key, 
		   const PathEncoding& path);
    };

    /**
     * disproof tree を検証
     */
    class DisproofTreeTraverser : public TreeTraverser
    {
      /** root から呼んでいない場合，isVisitedの判定ができないことがある*/
      bool isPartialStack;
    public:
      DisproofTreeTraverser(TreeWriter&, bool isPartialStack=false);
      ~DisproofTreeTraverser();
    protected:      
      void orNode(Move m, const CheckHashRecord *record, const HashKey& key, 
		  const PathEncoding& path);
      void andNode(Move, const CheckHashRecord *record, const HashKey& key, 
		   const PathEncoding& path);
    };
  } // namespace checkmate
} // namespace osl


#endif /* _CHECK_TREETRAVERSER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
