/* checkTableAnalyzer.cc
 */
#include "osl/checkmate/checkTableAnalyzer.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/checkMoveList.h"
#include "osl/checkmate/checkStack.h"
#include "osl/checkmate/proofDisProof.h"
#include "osl/moveVector.h"
#include <set>
#include <map>
#include <string>
#include <iostream>
#include <fstream>
#include <stdexcept>

namespace osl
{
  namespace checkmate
  {
    struct CorruptCheckTable : std::runtime_error
    {
      const CheckHashRecord *record;
      CorruptCheckTable(const CheckHashRecord *r, 
			const char *msg="CorruptCheckTable") 
	: std::runtime_error(msg), record(r)
      {
      }
    };
  
    void fancyShow(std::ostream& os, const ProofDisProof& pdp)
    {
      switch (pdp)
      {
      case CheckMate:
	os << "CheckMate";
	break;
      case NoEscape:
	os << "NoEscape";
	break;
      case NoCheckMate:
	os << "NoCheckMate";
	break;
      case PawnCheckMate:
	os << "PawnCheckMate";
	break;
      case LoopDetection:
	os << "LoopDetection";
	break;
      default:
	os << "(" << getProof(pdp) << "," << getDisProof(pdp) << ")";
      }
    }

    typedef std::set<const CheckHashRecord*> RecordSet;
    typedef std::multimap<int, const CheckMove*> CheckMoveMap;
    namespace CTA
    {
      struct TreeWriter
      {
	std::ostream& os;
	int curDepth;
	explicit TreeWriter(std::ostream& o)
	  : os(o), curDepth(0)
	{
	}
	void incDepth() { ++curDepth; }
	void decDepth() { --curDepth; }
	const std::string header() { return std::string(curDepth, '*'); }
	void showRecord(const CheckHashRecord *record)
	{
	  os << header() << ' ';
	  fancyShow(os, record->proofDisProof);
	  if (record->hasBestMove())
	  {
	    os << " best move ";
	    csaShow(os, record->bestMove->move);
	    os << "(" << record->bestMove->record << ")";
	  }
	  os << "\n";
	}
	void showMove(const CheckMove& m)
	{
	  os << header() << ' ';
	  csaShow(os, m.move);
	  os << " ";
	  if (m.record)
	    fancyShow(os, m.record->proofDisProof);
	  os << "\n";
	}
	void showMoveAndRecord(Move m, const CheckHashRecord *record)
	{
	  os << header() << ' ';
	  csaShow(os, m);
	  os << ' ';
	  fancyShow(os, record->proofDisProof);
	  if (record->isVisited)
	    os << " (v)";
	  if (record->isConfluence)
	    os << " (c)";
	  if (record->useMaxInsteadOfSum)
	    os << " (sum/max)";
	  os << ' ' << record << " up " << record->parent << " ";
	  if (record->hasBestMove() && record->bestMove->move)
	  {
	    os << " best move ";
	    csaShow(os, record->bestMove->move);
	    os << "(" << record->bestMove->record << ")";
	  }
	  os << "\n";
	}
	void showMoves(const MoveVector& moves)
	{
	  if (moves.size() == 0)
	    return;
	  os << 'T';	// terminal
	  for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
	  {
	    os << ' ';
	    csaShow(os, *p);
	  }
	  os << "\n";
	}
	void writeln(const char *msg)
	{
	  os << msg << "\n";
	}
      };
      struct TreeTraverser
      {
	TreeWriter writer;
	RecordSet visited;
	int maxDepth;
	bool expandFinalState, showTerminalMoves;
	TreeTraverser(std::ostream& o, int d, bool e, bool t)
	  : writer(o), maxDepth(d), expandFinalState(e), showTerminalMoves(t)
	{
	}
	void traverse(const CheckHashRecord *record);
	static bool isTerminal(const CheckHashRecord *record)
	{
	  return (! record) || record->needMoveGeneration();
	}
      };
      void TreeTraverser::traverse(const CheckHashRecord *record)
      {
	if (! visited.insert(record).second)
	{
	  writer.writeln("(confluence)");
	  if (! record->isConfluence)
	    writer.writeln(" not recognized !!");
	  return;
	}
	if ((! expandFinalState) && isFinal(record->proofDisProof))
	  return;
	writer.incDepth();
	if (writer.curDepth < maxDepth)
	{
	  // 末端ノードをまとめて表示
	  if (showTerminalMoves)
	  {
	    MoveVector moves;
	    for (CheckMoveList::const_iterator p=record->moves.begin(); 
		 p!=record->moves.end(); ++p)
	    {
	      if (isTerminal(p->record))
		moves.push_back(p->move);
	    }
	    writer.showMoves(moves);
	  }
	  // 展開したノードを proof number 順に表示 (本当は攻方受方を考慮)
	  CheckMoveMap m;
	  for (CheckMoveList::const_iterator p=record->moves.begin(); 
	       p!=record->moves.end(); ++p)
	  {
	    if (! isTerminal(p->record))
	      m.insert(std::make_pair(getProof(p->record->proofDisProof), &*p));
	  }
	  for (CheckMoveMap::const_iterator p=m.begin(); p!=m.end(); ++p)
	  {
	    writer.showMoveAndRecord(p->second->move, p->second->record);
	    traverse(p->second->record);
	  }
	}
	writer.decDepth();
      }
    }
    using namespace CTA;
  
    CheckTableAnalyzer::
    CheckTableAnalyzer()
    {
    }
  
    CheckTableAnalyzer::~CheckTableAnalyzer()
    {
    }

    void CheckTableAnalyzer::
    showTree(const CheckHashRecord *record, std::ostream& os,
	     int maxDepth, bool expandFinalState, bool showTerminalMoves) const
    {
      if (! record)
	return;
      TreeTraverser traverser(os, maxDepth, expandFinalState, showTerminalMoves);
      traverser.traverse(record);
    }

    static void traverse(const CheckHashRecord *record,
			 RecordSet& out)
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

    size_t CheckTableAnalyzer::treeSize(const CheckHashRecord *record) const
    {
      RecordSet nodes;
      traverse(record, nodes);
      return nodes.size();
    }

    static CheckStack checkAnalyzeStack;

    template <bool isProof>
    static bool traverseAndNodeList(const CheckHashRecord *record, 
				    const PathEncoding& path,
				    const CheckMoveList& l,
				    RecordSet& out, TreeWriter *writer);

    template <bool isProof>
    static void traverseOrNode(Move m, const CheckHashRecord *record,
			       const PathEncoding& path,
			       RecordSet& out, TreeWriter *writer=0)
    {
      if (checkAnalyzeStack.findNotLast(record))
      {
	if (writer)
	  writer->writeln("loop detection");
	assert(! isProof);
	return;
      }

      if (isProof && (! isCheckmateSuccess(record->proofDisProof)))
	throw CorruptCheckTable(record, "! isCheckmateSuccess in proof");
      if ((! isProof) 
	  && (! isCheckmateFail(record->proofDisProof))
	  && (! record->isLoopDetection(path))
	  && (! isPawnDropFoul(record->proofDisProof, m)))
	throw CorruptCheckTable(record, "! isCheckmateFail in disproof");

      if (record->moves.empty())
	return;	// isProof で，前の手が逃げる手になっていなかった時とか
      assert((!isProof) || record->hasBestMove());

      if (! out.insert(record).second)
      {
	if (writer)
	{
	  writer->writeln("confluence");
	  if (! record->isConfluence)
	    writer->writeln("UNRECOGNIZED confluence!");
	}
	return;
      }
      if (record->finalByDominance)
      {
	if (writer)
	  writer->writeln("finalByDominance");
	return;
      }
      if ((! isProof) && record->isLoopDetection(path))
      {
	if (record->finalByLoopToDominance)
	{
	  if (writer)
	    writer->writeln("loopToDominance");
	  return;
	}
      }
#if 0
      if (writer)
	writer->showRecord(record);
#endif
      if (traverseAndNodeList<isProof>(record, path, record->moves, out, writer))
	return;
      std::cerr << "corrupt (dis)proof tree\n";
      record->dump(std::cerr,2);
      if (isProof)
	throw CorruptCheckTable(record, "best move not fond in or-node");
      else
      {
	std::cerr << "GHI or possible bug!\n";
	std::cerr << "current stack was \n" << checkAnalyzeStack;
      }
    }


    template <bool isProof>
    static void traverseOrNodeList(const CheckHashRecord *record, 
				   const PathEncoding& path,
				   const CheckMoveList& l,
				   RecordSet& out, TreeWriter *writer)
    {
      for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
      {
	if ((! p->flags.isSet(MoveFlags::Solved)) 
	    && (isProof || (! p->record) || (! p->isLoopDetection(path)))
	    && writer)
	{
	  if (isProof
	      || (! ((record->proofDisProof != PawnCheckMate)
		     && p->flags.isSet(MoveFlags::NoPromote))))
	  {
	    writer->writeln("UNEXAMINED move!");
	    writer->showMove(*p);
	    writer->writeln("possible BUG\n");
	  }
	  if (! p->record)
	    continue;
	}
	if (! p->record)
	{
	  if ((!isProof) && (record->proofDisProof != PawnCheckMate)
	      && p->flags.isSet(MoveFlags::NoPromote))
	    continue;
	  std::cerr << "or-node list?\n";
	  record->dump();
	  continue;
	}
	if (writer)
	{
	  writer->showMove(*p);
	  writer->incDepth();
	}
	checkAnalyzeStack.push_back(CheckStackEntry(&*p, "OR", p->record));
	PathEncoding newPath = path;
	newPath.pushMove(p->move);
	traverseOrNode<isProof>(p->move, p->record, newPath, out, writer);
	checkAnalyzeStack.pop_back();
	if (writer)
	  writer->decDepth();
      }
    }

    template <bool isProof>
    static void traverseAndNode(Move, const CheckHashRecord *record,
				const PathEncoding& path,
				RecordSet& out, TreeWriter *writer=0)
    {
      if (checkAnalyzeStack.findNotLast(record))
      {
	if (writer)
	  writer->writeln("loop detection");
	assert(! isProof);
	return;
      }

      if (isProof)
	assert(isCheckmateSuccess(record->proofDisProof));
      else
	assert(isCheckmateFail(record->proofDisProof)
	       || record->isLoopDetection(path));

      if (! out.insert(record).second)
      {
	if (writer)
	{
	  writer->writeln("confluence");
	  if (! record->isConfluence)
	    writer->writeln("UNRECOGNIZED confluence!");
	}
	return;
      }
      if (record->finalByDominance)
      {
	if (writer)
	  writer->writeln("finalByDominance");
	return;
      }
#if 0
      if (writer)
	writer->showRecord(record);
#endif
      traverseOrNodeList<isProof>(record, path, record->moves, out, writer);
    }

    template <bool isProof>
    static bool traverseAndNodeList(const CheckHashRecord *record, 
				    const PathEncoding& path,
				    const CheckMoveList& l,
				    RecordSet& out, TreeWriter *writer)
    {
      for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
      {
	if ((isProof && (p->move == record->bestMove->move))
	    || ((!isProof) && p->record 
		&& (isCheckmateFail(p->record->proofDisProof)
		    || p->isLoopDetection(path))))
	{
	  if (writer)
	  {
	    writer->showMove(*p);
	    writer->incDepth();
	  }
	  PathEncoding newPath = path;
	  newPath.pushMove(p->move);
	  checkAnalyzeStack.push_back(CheckStackEntry(&*p, "AND", p->record));
	  traverseAndNode<isProof>(p->move, p->record, newPath, out, writer);
	  checkAnalyzeStack.pop_back();
	  if (writer)
	    writer->decDepth();
	  return true;		// (dis)proof found
	}
      }
      return false;		// oops!
    }


    static size_t examineProofTree(const CheckHashRecord *record,
				   const PathEncoding& path,
				   bool orNode, TreeWriter *writer)
    {
      if (! record)
	return 0;
      if ((! isFinal(record->proofDisProof))
	  &&  (! record->isLoopDetection(path)))
	return 0;

      RecordSet nodes;
      if (isCheckmateSuccess(record->proofDisProof))
      {
	if (orNode)			// 手番側が詰めた
	  traverseOrNode<true>(MOVE_INVALID, record, path, nodes, writer);
	else			// 手番側が詰まされた
	{
	  if (writer)
	    writer->incDepth();
	  traverseAndNode<true>(MOVE_INVALID, record, path, nodes, writer);
	  if (writer)
	    writer->decDepth();
	}
      }
      else
      {
	assert(isCheckmateFail(record->proofDisProof)
	       || record->isLoopDetection(path));
	if (orNode)			// 手番側が詰を逃れた
	  traverseOrNode<false>(MOVE_INVALID, record, path, nodes, writer);
	else			// 手番側が逃げられた
	{
	  if (writer)
	    writer->incDepth();
	  traverseAndNode<false>(MOVE_INVALID, record, path, nodes, writer);
	  if (writer)
	    writer->decDepth();
	}
      }
      return nodes.size();
    }
  } // namespace checkmate
} // namespace osl

size_t osl::checkmate::CheckTableAnalyzer::
proofTreeSize(const CheckHashRecord *record, const PathEncoding& path, 
	      bool orNode) const
{
  try
  {
    return examineProofTree(record, path, orNode, 0);
  }
  catch (CorruptCheckTable& t)
  {
    std::cerr << "corrupt tree was " << t.record << "\n";
    t.record->dump();
    std::cerr << "current stack was \n" << checkAnalyzeStack;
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
	      bool orNode, std::ostream& os) const
{
  TreeWriter writer(os);
  return examineProofTree(record, path, orNode, &writer);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
