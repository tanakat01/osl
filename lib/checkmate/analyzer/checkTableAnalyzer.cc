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


    static void examineProofTree(const CheckHashRecord *record,
				 const PathEncoding& path,
				 bool orNode, TreeWriter& writer,
				 size_t& tree_size, size_t& leaf_size,
				 size_t& fake_disproof)
    {
      tree_size = 1;
      leaf_size = 1;
      fake_disproof = 1;
      assert(record);
      assert(isCheckmateSuccess(record->proofDisProof));
      ProofTreeTraverser traverser(writer);
      if (orNode)			// 手番側が詰めた
	traverser.traverseOrNode(MOVE_INVALID, record, path, true);
      else			// 手番側が詰まされた
	traverser.traverseAndNode(MOVE_INVALID, record, path, true);
      tree_size = traverser.getVisited().size();
      leaf_size = traverser.getLeaves();
      fake_disproof = traverser.getFake();
    }

    static void examineDisproofTree(const CheckHashRecord *record,
				    const PathEncoding& path,
				    bool orNode, bool isPartialStack,
				    TreeWriter& writer,
				    size_t& tree_size, size_t& leaf_size,
				    size_t& fake_proof)
    {
      tree_size = 1;
      leaf_size = 1;
      fake_proof = 1;
      assert(record);
      if (! isCheckmateFail(record->proofDisProof))
      {
	if (! record->findLoop(path))
	{
	  assert(isPartialStack);
	  assert(! record->twins.empty());
	  return;
	}
      }
      DisproofTreeTraverser traverser(writer, isPartialStack);
      if (orNode)			// 手番側が詰を逃れた
	traverser.traverseOrNode(MOVE_INVALID, record, path, true);
      else			// 手番側が逃げられた
	traverser.traverseAndNode(MOVE_INVALID, record, path, true);
      tree_size = traverser.getVisited().size();
      leaf_size = traverser.getLeaves();
      fake_proof = traverser.getFake();
    }
    
    static void examineTreeGuess(const CheckHashRecord *record,
				 const PathEncoding& path,
				 bool orNode, bool isPartialStack,
				 TreeWriter& writer,
				 size_t& tree_size, size_t& leaf_size,
				 size_t& fake)
    {
      if (! record)
      {
	tree_size = 0;
	leaf_size = 0;
	fake = 0;
	return;
      }
      if ((! isFinal(record->proofDisProof))
	  &&  (! record->findLoop(path)))
      {
	tree_size = 1;
	leaf_size = 1;
	fake = 1;
	return;
      }
      if (isCheckmateFail(record->proofDisProof)
	  || record->findLoop(path))
      {
	examineDisproofTree(record, path, orNode, isPartialStack, 
			    writer, tree_size, leaf_size, fake);
      }
      else
      {
	examineProofTree(record, path, orNode, writer, tree_size, leaf_size,
			 fake);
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
  size_t leaf_size, fake_disproof;
  return proofTreeSize(record, path, orNode, leaf_size, fake_disproof);
}
size_t osl::checkmate::analyzer::CheckTableAnalyzer::
proofTreeSize(const CheckHashRecord *record, const PathEncoding& path, 
	      bool orNode, size_t& leaf_size, size_t& fake_disproof) const
{
  try
  {
    TreeWriter writer;
    size_t tree_size;
    examineProofTree(record, path, orNode, writer, tree_size, leaf_size, 
		     fake_disproof);
    return tree_size;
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
  size_t leaf_size, fake_proof;
  return disproofTreeSize(record, path, orNode, leaf_size, fake_proof, isPartialStack);
}

size_t osl::checkmate::analyzer::CheckTableAnalyzer::
disproofTreeSize(const CheckHashRecord *record, const PathEncoding& path, 
		 bool orNode, size_t& leaf_size, size_t& fake_proof,
		 bool isPartialStack) const
{
  try
  {
    TreeWriter writer;
    size_t tree_size;
    examineDisproofTree(record, path, orNode, isPartialStack, writer,
			tree_size, leaf_size, fake_proof);
    return tree_size;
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
  size_t leaf_size, fake_proof_or_disproof;
  return proofOrDisproofTreeSize(record, path, orNode, 
				 leaf_size, fake_proof_or_disproof, isPartialStack);
  
}

size_t osl::checkmate::analyzer::CheckTableAnalyzer::
proofOrDisproofTreeSize(const CheckHashRecord *record, const PathEncoding& path, 
			bool orNode, size_t& leaf_size, size_t& fake,
			bool isPartialStack) const
{
  try
  {
    TreeWriter writer;
    size_t tree_size;
    examineTreeGuess(record, path, orNode, isPartialStack, writer, 
		     tree_size, leaf_size, fake);
    return tree_size;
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
  size_t tree_size, leaf_size, fake;
  examineTreeGuess(record, path, orNode, isPartialStack, *writer,
		   tree_size, leaf_size, fake);
  return tree_size;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
