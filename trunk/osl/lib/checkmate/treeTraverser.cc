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
TreeTraverser::orNode(Move lastMove, const CheckHashRecord *record,
		      const PathEncoding& path)
{
  HashKey key;
  key.setPlayer(path.getTurn());
  checkAnalyzeStack.push_back(CheckStackEntry(0, "T-OR ", record, 
					      key, path));
  traverseOrNode(lastMove, record, key, path);
  checkAnalyzeStack.pop_back();
}

void osl::checkmate::
TreeTraverser::andNode(Move lastMove, const CheckHashRecord *record,
		       const PathEncoding& path)
{
  HashKey key;
  key.setPlayer(path.getTurn());
  checkAnalyzeStack.push_back(CheckStackEntry(0, "T-AND", record, 
					      key, path));
  traverseAndNode(lastMove, record, key, path);
  checkAnalyzeStack.pop_back();
}

void osl::checkmate::
TreeTraverser::traverseOrNode(Move lastMove, const CheckHashRecord *record,
			      const HashKey& key, const PathEncoding& path)
{
  if (checkAnalyzeStack.findNotLast(record)
      || record->isVisited)
  {
    writer.writeln("loop detection");
    assert(! isProof);
    return;
  }
  if ((! isProof) && record->isLoopDetection(path))
  {
    const Player attacker = alt(path.getTurn());
    if (checkAnalyzeStack.findCover(attacker, key, record)
	!= checkAnalyzeStack.end())
    {
      writer.writeln("loop detection (drop)");
      return;
    }
  }
  
  if (isProof && (! isCheckmateSuccess(record->proofDisProof)))
    throw CorruptCheckTable(record, "! isCheckmateSuccess in proof");
  if ((! isProof) 
      && (! isCheckmateFail(record->proofDisProof))
      && (! record->isLoopDetection(path))
      && (! isPawnDropFoul(record->proofDisProof, lastMove)))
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
  if (traverseAndNodeList(record, key, path, record->moves))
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
				  const HashKey& key, const PathEncoding& path,
				  const CheckMoveList& l)
{
  const bool nowLoopDetection = (! isCheckmateFail(record->proofDisProof))
    && record->isLoopDetection(path);
  if (nowLoopDetection && isProof)
  {
    throw CorruptCheckTable(record, "loop detection in proof?");
  }
  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    if ((!isProof) && (record->proofDisProof != PawnCheckMate)
	&& p->flags.isSet(MoveFlags::NoPromote))
      continue;
    if ((! nowLoopDetection) // ちょっと緩い
	&& ((! p->record) 
	    || (! p->flags.isSet(MoveFlags::Solved))))
    {
      csaShow(std::cerr, p->move);
      std::cerr << "\nUnexamined move?\n";
      record->dump();
      writer.writeln("UNEXAMINED move!");
      writer.showMove(record, *p);
      writer.writeln("possible BUG\n");
      throw CorruptCheckTable(record, "unexamined move in and-node");
    }
    if (! p->record)
      continue;
    if (nowLoopDetection
	&& (! p->isLoopDetection(path))
	&& (! isCheckmateFail(p->record->proofDisProof))
	&& (! isPawnDropFoul(p->record->proofDisProof, p->move)))
    {
      if (checkAnalyzeStack.findLoop(p->record) != checkAnalyzeStack.end())
	continue;
      if (isPartialStack)
	continue; // 反証した時には p->record->isVisited だったと思われる
#ifdef CHECKMATE_DEBUG
      std::cerr << "stack inspection problem in and-node? " << p->move << "\n";
#endif
      writer.showMove(record, *p);
      writer.writeln("possible BUG\n");
      throw CorruptCheckTable(record, "loop detection not confirmed in and-node");
    }
    if ((! isProof) && (! nowLoopDetection))
    {
      if (! isCheckmateFail(p->record->proofDisProof))
      {
	if (! ((record->proofDisProof == PawnCheckMate)
	       && (p->record->proofDisProof == NoEscape)))
	{
	  std::cerr << "checkmate fail parent\n";
	  record->dump();
	  std::cerr << "! checkmate fail child\n";
	  p->record->dump();
	  throw CorruptCheckTable(record, "bad aggregation in and-node");
	}
      }
    }
    
    writer.showMove(record, *p);
    writer.incDepth();

    PathEncoding newPath(path, p->move);
    const HashKey newKey = key.newHashWithMove(p->move);
    checkAnalyzeStack.push_back(CheckStackEntry(&*p, "T-OR ", p->record, 
						newKey, newPath));
    traverseOrNode(p->move, p->record, newKey, newPath);
    checkAnalyzeStack.pop_back();
    writer.decDepth();
  }
}

void osl::checkmate::
TreeTraverser::traverseAndNode(Move, const CheckHashRecord *record,
			       const HashKey& key, const PathEncoding& path)
{
  if (checkAnalyzeStack.findNotLast(record)
      || record->isVisited)
  {
    writer.writeln("loop detection");
    assert(! isProof);
    return;
  }
  if ((! isProof) && record->isLoopDetection(path))
  {
    const Player attacker = path.getTurn();
    if (checkAnalyzeStack.findCover(attacker, key, record)
	!= checkAnalyzeStack.end())
    {
      writer.writeln("loop detection (drop)");
      return;
    }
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
  traverseOrNodeList(record, key, path, record->moves);
}

bool osl::checkmate::
TreeTraverser::traverseAndNodeList(const CheckHashRecord *record, 
				   const HashKey& key, const PathEncoding& path,
				   const CheckMoveList& l)
{
  const bool noCheckMateWithoutLoop = isCheckmateFail(record->proofDisProof);
  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    if ((isProof && (p->move == record->bestMove->move))
	|| ((!isProof) && p->record 
	    && (isCheckmateFail(p->record->proofDisProof)
		|| ((! noCheckMateWithoutLoop)
		    && (p->isLoopDetection(path)
			|| p->record->isVisited
			|| checkAnalyzeStack.findNotLast(p->record) )))))
    {
      writer.showMove(record, *p);
      writer.incDepth();

      const PathEncoding newPath(path, p->move);
      const HashKey newKey = key.newHashWithMove(p->move);
      checkAnalyzeStack.push_back(CheckStackEntry(&*p, "T-AND", p->record, 
						  newKey, newPath));
      traverseAndNode(p->move, p->record, newKey, newPath);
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
