/* treeTraverser.cc
 */
#include "osl/checkmate/treeTraverser.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/corruptCheckTable.h"
#include <iostream>

osl::checkmate::
TreeTraverser::TreeTraverser(TreeWriter& w, bool p, bool partial)
  : writer(w), isProof(p), isPartialStack(partial)
{
}

osl::checkmate::
TreeTraverser::~TreeTraverser()
{
  if (checkAnalyzeStack.size())
  {
    std::cerr << "unexpected abort in TreeTraverser\n";
    std::cerr << "current stack was \n" << checkAnalyzeStack;
  }
}

void osl::checkmate::
TreeTraverser::orNode(Move m, const CheckHashRecord *record,
		      const PathEncoding& path)
{
  checkAnalyzeStack.push_back(CheckStackEntry(0, "T-OR ", record, path));
  traverseOrNode(m, record, path);
  checkAnalyzeStack.pop_back();
}

void osl::checkmate::
TreeTraverser::andNode(Move m, const CheckHashRecord *record,
			       const PathEncoding& path)
{
  checkAnalyzeStack.push_back(CheckStackEntry(0, "T-AND", record, path));
  traverseAndNode(m, record, path);
  checkAnalyzeStack.pop_back();
}

void osl::checkmate::
TreeTraverser::traverseOrNode(Move m, const CheckHashRecord *record,
			      const PathEncoding& path)
{
  if (checkAnalyzeStack.findNotLast(record)
      || record->isVisited)
  {
    writer.writeln("loop detection");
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

  if (! visited.insert(record).second)
  {
    writer.writeln("confluence");
    if (! record->isConfluence)
      writer.writeln("UNRECOGNIZED confluence!");
    return;
  }
  if (record->finalByDominance)
  {
    writer.writeln("finalByDominance");
    return;
  }
#if 0
  if ((! isProof) && record->isLoopDetection(path))
  {
    if (record->finalByLoopToDominance)
    {
      writer.writeln("loopToDominance");
      return;
    }
  }
#endif
  if (traverseAndNodeList(record, path, record->moves))
    return;
  if ((! isProof) && record->isLoopDetection(path))
  {
    if (isPartialStack)
      return; // 反証した時には p->record->isVisited だったと思われる
#ifdef CHECKMATE_DEBUG
    std::cerr << "maybe stack inspection problem in or-node\n";
#endif
  }
  std::cerr << "corrupt (dis)proof tree\n";
  throw CorruptCheckTable(record, "best move not fond in or-node");
}


void osl::checkmate::
TreeTraverser::traverseOrNodeList(const CheckHashRecord *record, 
				  const PathEncoding& path,
				  const CheckMoveList& l)
{
  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    if ((!isProof) && (record->proofDisProof != PawnCheckMate)
	&& p->flags.isSet(MoveFlags::NoPromote))
      continue;
    if ((! p->record) 
	|| ((! p->flags.isSet(MoveFlags::Solved))
	    && (! (record->isLoopDetection(path) && (! isProof)))))// ちょっと緩い
    {
      csaShow(std::cerr, p->move);
      std::cerr << "Unexamined move?\n";
      record->dump();
      writer.writeln("UNEXAMINED move!");
      writer.showMove(*p);
      writer.writeln("possible BUG\n");
      throw CorruptCheckTable(record, "unexamined move in and-node");
      continue;
    }

    if ((! isProof) && record->isLoopDetection(path)
	&& (! p->isLoopDetection(path))
	&& (! isCheckmateFail(p->record->proofDisProof)))
    {
      if (checkAnalyzeStack.find(p->record) != checkAnalyzeStack.end())
	continue;
      if (isPartialStack)
	continue; // 反証した時には p->record->isVisited だったと思われる
#ifdef CHECKMATE_DEBUG
      std::cerr << "stack inspection problem in and-node?\n";
#endif
      writer.showMove(*p);
      writer.writeln("possible BUG\n");
      throw CorruptCheckTable(record, "loop detection not confirmed in and-node");
    }

    writer.showMove(*p);
    writer.incDepth();

    PathEncoding newPath = path;
    newPath.pushMove(p->move);
    checkAnalyzeStack.push_back(CheckStackEntry(&*p, "T-OR ", p->record, 
						newPath));
    traverseOrNode(p->move, p->record, newPath);
    checkAnalyzeStack.pop_back();
    writer.decDepth();
  }
}

void osl::checkmate::
TreeTraverser::traverseAndNode(Move, const CheckHashRecord *record,
			       const PathEncoding& path)
{
  if (checkAnalyzeStack.findNotLast(record)
      || record->isVisited)
  {
    writer.writeln("loop detection");
    assert(! isProof);
    return;
  }

  if (isProof)
    assert(isCheckmateSuccess(record->proofDisProof));
  else
    assert(isCheckmateFail(record->proofDisProof)
	   || record->isLoopDetection(path));

  if (! visited.insert(record).second)
  {
    writer.writeln("confluence");
    if (! record->isConfluence)
      writer.writeln("UNRECOGNIZED confluence!");
    return;
  }
  if (record->finalByDominance)
  {
    writer.writeln("finalByDominance");
    return;
  }
  traverseOrNodeList(record, path, record->moves);
}

bool osl::checkmate::
TreeTraverser::traverseAndNodeList(const CheckHashRecord *record, 
				   const PathEncoding& path,
				   const CheckMoveList& l)
{
  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    if ((isProof && (p->move == record->bestMove->move))
	|| ((!isProof) && p->record 
	    && (isCheckmateFail(p->record->proofDisProof)
		|| p->isLoopDetection(path)
		|| p->record->isVisited
		|| checkAnalyzeStack.findNotLast(p->record) )))
    {
      writer.showMove(*p);
      writer.incDepth();

      PathEncoding newPath = path;
      newPath.pushMove(p->move);
      checkAnalyzeStack.push_back(CheckStackEntry(&*p, "T-AND", p->record, newPath));
      traverseAndNode(p->move, p->record, newPath);
      checkAnalyzeStack.pop_back();
      writer.decDepth();
      return true;		// (dis)proof found
    }
  }
  return false;		// oops!
}



/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
