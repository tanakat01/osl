/* checkTableAnalyzer.cc
 */
#include "osl/checkmate/checkTableAnalyzer.h"
#include "osl/checkmate/treeWriter.h"
#include "osl/checkmate/treeTraverser.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/checkMoveList.h"
#include "osl/checkmate/proofDisProof.h"
#include "osl/checkmate/corruptCheckTable.h"
#include "osl/checkmate/recordSet.h"
#include "osl/checkmate/showAllTree.h"
#include <boost/scoped_ptr.hpp>
#include <iostream>
#include <fstream>

namespace osl
{
  namespace checkmate
  {
    static void traverse(const CheckHashRecord *record, RecordSet& out)
    {
      if (! record)
	return;
      if (! out.insert(record).second)
	return;
    
      for (CheckMoveList::const_iterator p=record->moves.begin();
	   p!=record->moves.end(); ++p)
      {
	traverse(p->record, out);
      }
    }


    static size_t examineProofTree(const CheckHashRecord *record,
				   const PathEncoding& path,
				   bool orNode, bool isPartialStack,
				   TreeWriter& writer)
    {
      if (! record)
	return 0;
      if ((! isFinal(record->proofDisProof))
	  &&  (! record->isLoopDetection(path)))
	return 0;

      if (isCheckmateFail(record->proofDisProof)
	  || record->isLoopDetection(path))
      {
	TreeTraverser traverser(writer, false, isPartialStack);
	if (orNode)			// 手番側が詰を逃れた
	  traverser.orNode(MOVE_INVALID, record, path);
	else			// 手番側が逃げられた
	  traverser.andNode(MOVE_INVALID, record, path);
	return traverser.getVisited().size();
      }
      else
      {
	assert(isCheckmateSuccess(record->proofDisProof));
	TreeTraverser traverser(writer, true); // 詰の時は isPartialStack は関係ない
	if (orNode)			// 手番側が詰めた
	  traverser.orNode(MOVE_INVALID, record, path);
	else			// 手番側が詰まされた
	  traverser.andNode(MOVE_INVALID, record, path);
	return traverser.getVisited().size();
      }
    }
  } // namespace checkmate
} // namespace osl

osl::checkmate::
CheckTableAnalyzer::CheckTableAnalyzer(bool outline)
  : useOutlineFormat(outline)
{
}
  
osl::checkmate::
CheckTableAnalyzer::~CheckTableAnalyzer()
{
}

void osl::checkmate::CheckTableAnalyzer::
showTree(const CheckHashRecord *record, std::ostream& os,
	 int maxDepth, bool expandFinalState, bool showTerminalMoves,
	 size_t threshold) const
{
  if (! record)
    return;
  ShowAllTree traverser(os, maxDepth, expandFinalState, showTerminalMoves);
  if (useOutlineFormat)
    traverser.showOutline(record);
  else
    traverser.showDot(record, threshold);
}

size_t osl::checkmate::
CheckTableAnalyzer::treeSize(const CheckHashRecord *record) const
{
  RecordSet nodes;
  traverse(record, nodes);
  return nodes.size();
}

size_t osl::checkmate::CheckTableAnalyzer::
proofTreeSize(const CheckHashRecord *record, const PathEncoding& path, 
	      bool orNode, bool isPartialStack) const
{
  try
  {
    TreeWriter writer;
    return examineProofTree(record, path, orNode, isPartialStack, writer);
  }
  catch (CorruptCheckTable& t)
  {
    std::cerr << t.what() << ", corrupt tree was " << t.record << "\n";
    t.record->dump();
    const char *filename = "checkmate-oops.log";
    std::ofstream os(filename);
    std::cerr << "entire tree is being written in " << filename << "\n";
    CheckTableAnalyzer a;
    a.showTree(record, os, 100, true, true);
    throw;
  }
}

size_t osl::checkmate::CheckTableAnalyzer::
showProofTree(const CheckHashRecord *record, const PathEncoding& path,
	      bool orNode, std::ostream& os, bool isPartialStack) const
{
  boost::scoped_ptr<TreeWriter> writer;
  if (useOutlineFormat)
    writer.reset(new TreeStreamWriter(&os, true));
  else 
    writer.reset(new DotWriter(os));
  return examineProofTree(record, path, orNode, isPartialStack, *writer);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
