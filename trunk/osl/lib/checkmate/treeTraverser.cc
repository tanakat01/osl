/* treeTraverser.cc
 */
#include "osl/checkmate/treeTraverser.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/corruptCheckTable.h"
#include <iostream>

osl::checkmate::
TreeTraverser::TreeTraverser(TreeWriter& w, bool p)
  : writer(w), isProof(p)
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
TreeTraverser::traverseOrNode(Move m, const CheckHashRecord *record,
			      const PathEncoding& path)
{
  if (checkAnalyzeStack.findNotLast(record))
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
  if ((! isProof) && record->isLoopDetection(path))
  {
    if (record->finalByLoopToDominance)
    {
      writer.writeln("loopToDominance");
      return;
    }
  }
  if (traverseAndNodeList(record, path, record->moves))
    return;
  std::cerr << "corrupt (dis)proof tree\n";
  record->dump(std::cerr,2);
  if (isProof)
    throw CorruptCheckTable(record, "best move not fond in or-node");
  else
  {
    std::cerr << "GHI or possible bug!\n";
    throw CorruptCheckTable(record, "best move not fond in or-node");
    std::cerr << "current stack was \n" << checkAnalyzeStack;
  }
}


void osl::checkmate::
TreeTraverser::traverseOrNodeList(const CheckHashRecord *record, 
				  const PathEncoding& path,
				  const CheckMoveList& l)
{
  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    if ((! p->flags.isSet(MoveFlags::Solved)) 
	&& (isProof || (! p->record) || (! p->isLoopDetection(path))))
    {
      if (isProof
	  || (! ((record->proofDisProof != PawnCheckMate)
		 && p->flags.isSet(MoveFlags::NoPromote))))
      {
	writer.writeln("UNEXAMINED move!");
	writer.showMove(*p);
	writer.writeln("possible BUG\n");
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
    writer.showMove(*p);
    writer.incDepth();

    PathEncoding newPath = path;
    newPath.pushMove(p->move);
    checkAnalyzeStack.push_back(CheckStackEntry(&*p, "OR ", p->record, newPath));
    traverseOrNode(p->move, p->record, newPath);
    checkAnalyzeStack.pop_back();
    writer.decDepth();
  }
}

void osl::checkmate::
TreeTraverser::traverseAndNode(Move, const CheckHashRecord *record,
			       const PathEncoding& path)
{
  if (checkAnalyzeStack.findNotLast(record))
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
		|| checkAnalyzeStack.findNotLast(p->record) )))
    {
      writer.showMove(*p);
      writer.incDepth();

      PathEncoding newPath = path;
      newPath.pushMove(p->move);
      checkAnalyzeStack.push_back(CheckStackEntry(&*p, "AND", p->record, newPath));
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
