/* treeTraverser.cc
 */
#include "osl/checkmate/treeTraverser.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/corruptCheckTable.h"
#include <iostream>

namespace osl
{
  namespace checkmate
  {
    inline bool findLoopToStack(const TwinList& l, const CheckStack& s)
    {
#if 0
      // TODO: これでkisenNoCheck/251.csa でこけるのはなぜ?
      for (TwinList::const_iterator p=l.begin(); p!=l.end(); ++p)
      {
	if (p->loopTo 
	    && (p->loopTo->isVisited || s.findLoop(p->loopTo)))
	  return true;
      }
#else
      for (CheckStack::const_iterator p=s.begin(); p!=s.end(); ++p)
      {
	if (l.findLoopTo(p->record))
	  return true;
      }
#endif
      return false;
    }
  }
}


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
  if ((! isProof) 
      && (! record->twins.empty()))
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
      && (! record->findLoop(path))
      && (! findLoopToStack(record->twins, checkAnalyzeStack))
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
  if ((! isProof) && record->findLoop(path))
  {
    if (isPartialStack)
      return; // 反証した時には p->record->isVisited だったと思われる
#ifdef CHECKMATE_DEBUG
    std::cerr << "maybe stack inspection problem in or-node\n";
#endif
  }
  std::cerr << "corrupt (dis)proof tree\n";
  throw CorruptCheckTable(record, "best move not found in or-node");
}


void osl::checkmate::
TreeTraverser::traverseOrNodeList(const CheckHashRecord *record, 
				  const HashKey& key, const PathEncoding& path,
				  const CheckMoveList& l)
{
  const bool nowLoopDetection = (! isProof)
    && (! isCheckmateFail(record->proofDisProof))
    && (! record->twins.empty());
  if (record->findLoop(path) && isProof)
  {
    throw CorruptCheckTable(record, "loop detection in proof?");
  }
  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    if ((!isProof) && (record->proofDisProof != PawnCheckMate)
	&& p->flags.isSet(MoveFlags::NoPromote))
      continue;
    const bool loopToStack = p->record && 
      findLoopToStack(p->record->twins, checkAnalyzeStack);
    if ((! nowLoopDetection) // ちょっと緩い
	&& (! loopToStack)
	&& ((! p->record) || (! p->flags.isSet(MoveFlags::Solved))))
    {
#ifdef CHECK_ABSORB_LOOP
      if ((! isProof) && p->record
	  && (isCheckmateFail(p->record->proofDisProof)))
      {
	// CHECK_ABSORB_LOOP 関係で Solved をつけ忘れることがあるらしい
      }
      else
#endif
      {
	if (isPartialStack)
	  continue;
	
	csaShow(std::cerr, p->move);
	std::cerr << "\nUnexamined move?\n";
	record->dump();
	writer.writeln("UNEXAMINED move!");
	writer.showMove(record, *p);
	writer.writeln("possible BUG\n");
	throw CorruptCheckTable(record, "unexamined move in and-node");
      }
    }
    if (! p->record)
      continue;
    const TwinEntry *loopInNextMove = p->findLoop(path);
    if (nowLoopDetection
	&& (! loopInNextMove)
	&& (! isCheckmateFail(p->record->proofDisProof))
	&& (! loopToStack)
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
      if ((! isCheckmateFail(p->record->proofDisProof))
	  && (! loopToStack))
      {
	if (! ((record->proofDisProof == PawnCheckMate)
	       && (p->record->proofDisProof == NoEscape)))
	{
	  std::cerr << "path " << path << " -> " << PathEncoding(path, p->move)
		    << "\n";
	  std::cerr << "checkmate fail parent " << record << "\n";
	  record->dump();
	  std::cerr << "! checkmate fail child\n";
	  std::cerr << "loopInNextMove " << loopInNextMove << "\n";
	  if (loopInNextMove)
	    std::cerr << "loopInNextMove->loopTo " << loopInNextMove->loopTo
		      << "\n";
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
  if ((! isProof) && (! record->twins.empty()))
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
	   || findLoopToStack(record->twins, checkAnalyzeStack)
	   || record->findLoop(path));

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
  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    if ((isProof && (p->move == record->bestMove->move))
	|| ((!isProof) && p->record 
	    && (isCheckmateFail(p->record->proofDisProof)
		|| (p->findLoop(path)
		    || p->record->isVisited
		    || findLoopToStack(p->record->twins, checkAnalyzeStack)
		    || checkAnalyzeStack.findNotLast(p->record) ))))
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
