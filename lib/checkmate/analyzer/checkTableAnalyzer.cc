/* checkTableAnalyzer.cc
 */
#include "osl/checkmate/analyzer/checkTableAnalyzer.h"
#include "osl/checkmate/analyzer/treeWriter.h"
#include "osl/checkmate/analyzer/proofTreeTraverser.h"
#include "osl/checkmate/analyzer/disproofTreeTraverser.h"
#include "osl/checkmate/analyzer/recordSet.h"
#include "osl/checkmate/analyzer/showAllTree.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/checkMoveList.h"
#include "osl/checkmate/proofDisProof.h"
#include "osl/checkmate/corruptCheckTable.h"
#include <boost/scoped_ptr.hpp>
#include <iostream>
#include <fstream>

namespace osl
{
  namespace checkmate
  {
    using namespace analyzer;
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
				   bool orNode, TreeWriter& writer)
    {
      assert(record);
      assert(isCheckmateSuccess(record->proofDisProof));
      ProofTreeTraverser traverser(writer);
      if (orNode)			// 手番側が詰めた
	traverser.traverseOrNode(MOVE_INVALID, record, path);
      else			// 手番側が詰まされた
	traverser.traverseAndNode(MOVE_INVALID, record, path);
      return traverser.getVisited().size();
    }

    static size_t examineDisproofTree(const CheckHashRecord *record,
				      const PathEncoding& path,
				      bool orNode, bool isPartialStack,
				      TreeWriter& writer)
    {
      assert(record);
      if (! isCheckmateFail(record->proofDisProof))
      {
	if (! record->findLoop(path))
	{
	  assert(isPartialStack);
	  assert(! record->twins.empty());
	  return 0;
	}
      }
      DisproofTreeTraverser traverser(writer, isPartialStack);
      if (orNode)			// 手番側が詰を逃れた
	traverser.traverseOrNode(MOVE_INVALID, record, path);
      else			// 手番側が逃げられた
	traverser.traverseAndNode(MOVE_INVALID, record, path);
      return traverser.getVisited().size();
    }
    
    static size_t examineTreeGuess(const CheckHashRecord *record,
				   const PathEncoding& path,
				   bool orNode, bool isPartialStack,
				   TreeWriter& writer)
    {
      if (! record)
	return 0;
      if ((! isFinal(record->proofDisProof))
	  &&  (! record->findLoop(path)))
	return 0;

      if (isCheckmateFail(record->proofDisProof)
	  || record->findLoop(path))
      {
	return examineDisproofTree(record, path, orNode, isPartialStack, 
				   writer);
      }
      else
      {
	return examineProofTree(record, path, orNode, writer);
      }
    }
  } // namespace checkmate
} // namespace osl

osl::checkmate::analyzer::
CheckTableAnalyzer::CheckTableAnalyzer(bool outline)
  : useOutlineFormat(outline)
{
}
  
osl::checkmate::analyzer::
CheckTableAnalyzer::~CheckTableAnalyzer()
{
}

void osl::checkmate::analyzer::CheckTableAnalyzer::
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

size_t osl::checkmate::analyzer::
CheckTableAnalyzer::treeSize(const CheckHashRecord *record) const
{
  RecordSet nodes;
  traverse(record, nodes);
  return nodes.size();
}

size_t osl::checkmate::analyzer::CheckTableAnalyzer::
proofTreeSize(const CheckHashRecord *record, const PathEncoding& path, 
	      bool orNode) const
{
  try
  {
    TreeWriter writer;
    return examineProofTree(record, path, orNode, writer);
  }
  catch (CorruptCheckTable& t)
  {
    std::cerr << t.what() << ", corrupt tree was " << t.record << "\n";
    t.record->dump();
    throw;
  }
}

size_t osl::checkmate::analyzer::CheckTableAnalyzer::
disproofTreeSize(const CheckHashRecord *record, const PathEncoding& path, 
		 bool orNode, bool isPartialStack) const
{
  try
  {
    TreeWriter writer;
    return examineDisproofTree(record, path, orNode, isPartialStack, writer);
  }
  catch (CorruptCheckTable& t)
  {
    std::cerr << t.what() << ", corrupt tree was " << t.record << "\n";
    t.record->dump();
    throw;
  }
}

size_t osl::checkmate::analyzer::CheckTableAnalyzer::
proofOrDisproofTreeSize(const CheckHashRecord *record, const PathEncoding& path, 
			bool orNode, bool isPartialStack) const
{
  try
  {
    TreeWriter writer;
    return examineTreeGuess(record, path, orNode, isPartialStack, writer);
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

size_t osl::checkmate::analyzer::CheckTableAnalyzer::
showProofTree(const CheckHashRecord *record, const PathEncoding& path,
	      bool orNode, std::ostream& os, bool isPartialStack) const
{
  boost::scoped_ptr<TreeWriter> writer;
  if (useOutlineFormat)
    writer.reset(new TreeStreamWriter(&os, true));
  else 
    writer.reset(new DotWriter(os));
  return examineTreeGuess(record, path, orNode, isPartialStack, *writer);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
