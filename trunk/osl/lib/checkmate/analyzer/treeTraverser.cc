/* treeTraverser.cc
 */
#include "osl/checkmate/analyzer/treeTraverser.h"
#include "osl/checkmate/analyzer/proofTreeTraverser.h"
#include "osl/checkmate/analyzer/disproofTreeTraverser.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/corruptCheckTable.h"
#include "osl/checkmate/pawnCheckmateMoves.h"
#include <iostream>

namespace osl
{
  namespace checkmate
  {
    inline bool findLoopToStackByTwins(const TwinList& l, const CheckStack& s)
    {
      for (TwinList::const_iterator p=l.begin(); p!=l.end(); ++p)
      {
	if (p->loopTo 
	    && (p->loopTo->isVisited || (s.findLoop(p->loopTo) != s.end())))
	  return true;
      }
      return false;
    }

    inline bool findLoopToStackByStack(const TwinList& l, const CheckStack& s)
    {
      for (CheckStack::const_iterator p=s.begin(); p!=s.end(); ++p)
      {
	if (l.findLoopTo(p->record))
	{
	  return true;
	}
      }
      return false;
    }
    inline bool findLoopToStack(const TwinList& l, const CheckStack& s)
    {
      const bool byTwins = findLoopToStackByTwins(l, s);
      //const bool byStack = findLoopToStackByStack(l, s);
      return byTwins;
    }
  }
}

osl::checkmate::analyzer::
TreeTraverser::TreeTraverser(TreeWriter& w) : writer(w), leaves(0)
{
}

osl::checkmate::analyzer::
TreeTraverser::~TreeTraverser()
{
  if (analyzerStack.size())
  {
    std::cerr << "unexpected abort in TreeTraverser\n";
    std::cerr << "current stack was \n" << analyzerStack;
  }
}

void osl::checkmate::analyzer::
TreeTraverser::traverseOrNode(Move lastMove, const CheckHashRecord *record,
			      const PathEncoding& path)
{
  HashKey key;
  key.setPlayer(path.getTurn());
  analyzerStack.push_back(CheckStackEntry(0, "T-OR ", record, 
					      key, path));
  orNode(lastMove, record, key, path);
  analyzerStack.pop_back();
}

void osl::checkmate::analyzer::
TreeTraverser::traverseAndNode(Move lastMove, const CheckHashRecord *record,
			       const PathEncoding& path)
{
  HashKey key;
  key.setPlayer(path.getTurn());
  analyzerStack.push_back(CheckStackEntry(0, "T-AND", record, 
					      key, path));
  andNode(lastMove, record, key, path);
  analyzerStack.pop_back();
}


/* ------------------------------------------------------------------------- */
// ProofTreeTraverser

osl::checkmate::analyzer::
ProofTreeTraverser::ProofTreeTraverser(TreeWriter& w)
  : TreeTraverser(w)
{
}
osl::checkmate::analyzer::
ProofTreeTraverser::~ProofTreeTraverser()
{
}

void osl::checkmate::analyzer::
ProofTreeTraverser::orNode(Move lastMove, const CheckHashRecord *record,
			   const HashKey& key, const PathEncoding& path)
{
  assert(! analyzerStack.findNotLast(record));
  assert(! record->isVisited);

  // stack 中に優越関係がある局面があれば，不詰と判断することが妥当だが，
  // 優越関係を使わずに探索した場合は，そのような証明木を得ることがあるので
  // ここでは確認しない．

  // 証明木の条件
  if (! isCheckmateSuccess(record->proofDisProof))
    throw CorruptCheckTable(record, "! isCheckmateSuccess in proof");

  // 指手がない時は信用
  if (record->moves.empty())
    return;	// isProof で，前の手が逃げる手になっていなかった時とか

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
  if (! record->hasBestMove())
    throw CorruptCheckTable(record, "best move not recorded");

  const CheckMoveList& l = record->moves;
  // ここはOrNode なのでどれか一つを選ぶ
  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    if (p->move == record->bestMove->move)
    {
      assert(p->record);
      writer.showMove(record, *p);
      writer.incDepth();

      const PathEncoding newPath(path, p->move);
      const HashKey newKey = key.newHashWithMove(p->move);
      analyzerStack.push_back(CheckStackEntry(&*p, "P-AND", p->record, 
						  newKey, newPath));
      ProofTreeTraverser::andNode(p->move, p->record, newKey, newPath);
      analyzerStack.pop_back();
      writer.decDepth();
      return;		// (dis)proof found
    }
  }

  // 証明に必要な指手を見つけられなかった
  std::cerr << "corrupt proof tree\n";
  throw CorruptCheckTable(record, "best move not found in proof or-node");
}


void osl::checkmate::analyzer::
ProofTreeTraverser::andNode(Move, const CheckHashRecord *record,
			    const HashKey& key, const PathEncoding& path)
{
  if (! visited.insert(record).second)
  {
    writer.writeln("confluence");
    if (! record->isConfluence)
      writer.writeln("UNRECOGNIZED confluence!");
    return;
  }

  assert(isCheckmateSuccess(record->proofDisProof));
  assert(! analyzerStack.findNotLast(record));
  assert(! record->isVisited);
  // TODO: 追及 path によっては詰になるノードを詰と扱って弊害があるグ
  // ラフはあるか? あるとするとアルゴリズムの変更が必要
  // 825棋譜の104手付近でおこる
  // assert(! record->findLoop(path));

  // stack 中に優越関係がある局面があれば，不詰と判断することが妥当だが，
  // 優越関係を使わずに探索した場合は，そのような証明木を得ることがあるので
  // ここでは確認しない．

  if (record->finalByDominance)
  {
    writer.writeln("finalByDominance");
    return;
  }  

  const CheckMoveList& l = record->moves;
  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    const bool loopToStack = p->record && 
      findLoopToStack(p->record->twins, analyzerStack);
    if (loopToStack)
    {
      std::cerr << "ineffective proof solution\n";
    }
    if ((! p->record) || (! p->flags.isSet(MoveFlags::Solved)))
    {
      csaShow(std::cerr, p->move);
      std::cerr << "\nUnexamined move?\n";
      record->dump();
      writer.writeln("UNEXAMINED move!");
      writer.showMove(record, *p);
      writer.writeln("possible BUG\n");
      throw CorruptCheckTable(record, "unexamined move in proof and-node");
    }
#ifndef NDEBUG
    const TwinEntry *loopInNextMove = p->findLoop(path);
    assert(! loopInNextMove);
#endif
    writer.showMove(record, *p);
    writer.incDepth();

    PathEncoding newPath(path, p->move);
    const HashKey newKey = key.newHashWithMove(p->move);
    analyzerStack.push_back(CheckStackEntry(&*p, "P-OR ", p->record, 
					    newKey, newPath));
    ProofTreeTraverser::orNode(p->move, p->record, newKey, newPath);
    analyzerStack.pop_back();
    writer.decDepth();
  }
}

/* ------------------------------------------------------------------------- */
// DisproofTreeTraverser

osl::checkmate::analyzer::
DisproofTreeTraverser::DisproofTreeTraverser(TreeWriter& w, bool partial)
  : TreeTraverser(w), isPartialStack(partial)
{
}
osl::checkmate::analyzer::
DisproofTreeTraverser::~DisproofTreeTraverser()
{
}

void osl::checkmate::analyzer::
DisproofTreeTraverser::orNode(Move lastMove, const CheckHashRecord *record,
			      const HashKey& key, const PathEncoding& path)
{
  if (! visited.insert(record).second)
  {
    writer.writeln("confluence");
    if (! record->isConfluence)
      writer.writeln("UNRECOGNIZED confluence!");
    return;
  }

  if (analyzerStack.findNotLast(record) || record->isVisited)
  {
    writer.writeln("loop detection");
    return;
  }
  if (record->finalByDominance)
  {
    writer.writeln("finalByDominance");
    return;
  }
  if (! record->twins.empty())
  {
    // stack 中に優越関係がある局面があれば，不詰
    const Player attacker = alt(path.getTurn());
    if (analyzerStack.findCover(attacker, key, record) != analyzerStack.end())
    {
      writer.writeln("loop detection (drop)");
      return;
    }
  }

  const bool loopFound = record->findLoop(path);
  const bool loopToStackFound = findLoopToStack(record->twins, analyzerStack);
  if ((! isCheckmateFail(record->proofDisProof))
      && (! loopFound) && (! loopToStackFound)
      && (! isPawnDropFoul(record->proofDisProof, lastMove)))
    throw CorruptCheckTable(record, "! isCheckmateFail in disproof");

  // 指手がない時は信用
  if (record->moves.empty())
    return;

  const CheckMoveList& l = record->moves;
  // ここはOrNode なのでどれか一つを選ぶ
  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    if (! p->record)
      continue;
    if (isCheckmateFail(p->record->proofDisProof)
	|| p->findLoop(path)
	|| p->record->isVisited
	|| findLoopToStack(p->record->twins, analyzerStack)
	|| analyzerStack.findNotLast(p->record))
    {
      writer.showMove(record, *p);
      writer.incDepth();

      const PathEncoding newPath(path, p->move);
      const HashKey newKey = key.newHashWithMove(p->move);
      analyzerStack.push_back(CheckStackEntry(&*p, "D-AND", p->record, 
					      newKey, newPath));
      DisproofTreeTraverser::andNode(p->move, p->record, newKey, newPath);
      analyzerStack.pop_back();
      writer.decDepth();
      return;		// disproof found
    }
  }

  // 反証に必要な指手を見つけられなかった
  if (isPartialStack && (loopFound || loopToStackFound))
    return; // 反証した時には p->record->isVisited だったと思われる
  std::cerr << "corrupt (dis)proof tree\n";
  throw CorruptCheckTable(record, "best move not found in disproof or-node");
}

void osl::checkmate::analyzer::
DisproofTreeTraverser::andNode(Move, const CheckHashRecord *record,
			       const HashKey& key, const PathEncoding& path)
{
  if (! visited.insert(record).second)
  {
    writer.writeln("confluence");
    if (! record->isConfluence)
      writer.writeln("UNRECOGNIZED confluence!");
    return;
  }
  if (analyzerStack.findNotLast(record) || record->isVisited)
  {
    writer.writeln("loop detection");
    return;
  }
  if (! record->twins.empty())
  {
    const Player attacker = path.getTurn();
    if (analyzerStack.findCover(attacker, key, record) != analyzerStack.end())
    {
      writer.writeln("loop detection (drop)");
      return;
    }
  }

  assert(isCheckmateFail(record->proofDisProof)
	 || findLoopToStack(record->twins, analyzerStack)
	 || record->findLoop(path));

  if (record->finalByDominance)
  {
    writer.writeln("finalByDominance");
    return;
  }

  const CheckMoveList& l = record->moves;
  const bool nowLoopDetection = ! isCheckmateFail(record->proofDisProof);

  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    if ((record->proofDisProof != PawnCheckMate)
	&& p->flags.isSet(MoveFlags::NoPromote))
      continue; // NoPromote は試す必要がない

    if (! p->record)
    {
      if (nowLoopDetection && isPartialStack)
	continue;		// ここで visited だったはず
    }

    if (analyzerStack.findLoop(p->record) != analyzerStack.end())
      continue;
    const bool loopToStack = findLoopToStack(p->record->twins, analyzerStack);

    if (isPawnDropFoul(p->record->proofDisProof, p->move))
      continue;

    // 基本的に Solved マークがついているはず
    if ((! p->flags.isSet(MoveFlags::Solved))
	&& isCheckmateFail(record->proofDisProof)
	&& (! loopToStack))
    {
      if (isPartialStack)
	continue;		// 本来はloopToStack だった可能性あり
#ifdef CHECK_ABSORB_LOOP
      if (isCheckmateFail(p->record->proofDisProof))
      {
	// CHECK_ABSORB_LOOP 関係で Solved をつけ忘れることがあるらしい
      }
      else
#endif
      {
	csaShow(std::cerr, p->move);
	std::cerr << "\nUnexamined move?\n";
	record->dump();
	if (p->record)
	  p->record->dump();
	writer.writeln("UNEXAMINED move!");
	writer.showMove(record, *p);
	writer.writeln("possible BUG\n");
	throw CorruptCheckTable(record, "unexamined move in disproof and-node");
      }
    }

    const TwinEntry *loopInNextMove = p->findLoop(path);
    // isCheckmateFail だったら子供もそうあるべき
    if (isCheckmateFail(p->record->proofDisProof))
    {
      if ((! isCheckmateFail(p->record->proofDisProof))
	  && (! loopToStack))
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
    else
    {
      // ループによる反証
      if ((! loopInNextMove)
	  && (! isCheckmateFail(p->record->proofDisProof))
	  && (! loopToStack))
      {
	// loop detection は isPartialStack の時は確認できなくてもしょうがない
	if (isPartialStack)
	  continue; // 反証した時には p->record->isVisited だったと思われる
	std::cerr << "not confirmed in loop" << p->move << "\n";
	if (PawnCheckmateMoves::effectiveOnlyIfPawnCheckmate(p->move))
	  continue;		// GHI + NoPromote と信じる
	if (p->record)
	  p->record->dump();
	writer.showMove(record, *p);
	writer.writeln("possible BUG\n");
	throw CorruptCheckTable(record, "loop detection not confirmed in disproof and-node");
      }
    }
    
    writer.showMove(record, *p);
    writer.incDepth();

    PathEncoding newPath(path, p->move);
    const HashKey newKey = key.newHashWithMove(p->move);
    analyzerStack.push_back(CheckStackEntry(&*p, "D-OR ", p->record, 
					    newKey, newPath));
    DisproofTreeTraverser::orNode(p->move, p->record, newKey, newPath);
    analyzerStack.pop_back();
    writer.decDepth();
  }
}




/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
