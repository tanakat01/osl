/* proofTreeTraverser.cc
 */
#include "osl/checkmate/analyzer/proofTreeTraverser.h"
#include "osl/checkmate/analyzer/disproofTreeTraverser.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/corruptCheckTable.h"
#include <iostream>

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
  {
    leaves.insert(record);
    fake_leaves.insert(record);
    return;	// isProof で，前の手が逃げる手になっていなかった時とか
  }
  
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
  bool check_move_found = false;
  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    const PathEncoding newPath(path, p->move);
    if (p->move == record->bestMove->move)
    {
      assert(p->record);
      writer.showMove(record, *p);
      writer.incDepth();
      const int tree_size_before = visited.size();
      const int leaf_size_before = getLeaves();
      
      const HashKey newKey = key.newHashWithMove(p->move);
      analyzerStack.push_back(CheckStackEntry(&*p, "P-AND", p->record, 
					      newKey, newPath));
      ProofTreeTraverser::andNode(p->move, p->record, newKey, newPath);
      analyzerStack.pop_back();

      writer.decDepth();
      const int tree_size_after = visited.size();
      const int leaf_size_after = getLeaves();
      writer.showMove(record, *p, tree_size_after - tree_size_before,
		      leaf_size_after - leaf_size_before);
      if (! count_fakes)
	return;
      check_move_found = true;
    }
    else if (count_fakes && p->record)
    {
      if (! isFinal(p->record->proofDisProof))
	fake_count += getDisProof(p->record->proofDisProof);
      else if (isCheckmateFail(p->record->proofDisProof)
	       || p->record->findLoop(newPath)) // Checkmate や NoEscapeは除外
      {
	TreeWriter writer;
	DisproofTreeTraverser traverser(writer, true);
	traverser.traverseOrNode(MOVE_INVALID, p->record, newPath, false);
	fake_leaves.insert(traverser.getLeaveSet().begin(),
			   traverser.getLeaveSet().end());
      }
    }
  }

  // 証明に必要な指手を見つけられなかった
  if (! check_move_found)
  {
    std::cerr << "corrupt proof tree\n";
    throw CorruptCheckTable(record, "best move not found in proof or-node");
  }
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
    leaves.insert(record);
    fake_leaves.insert(record);
    writer.writeln("finalByDominance");
    return;
  }  
  
  const CheckMoveList& l = record->moves;
  if (l.empty())
  {
    leaves.insert(record);
    fake_leaves.insert(record);
    return;
  }
  
  for (CheckMoveList::const_iterator p=l.begin(); p!=l.end(); ++p)
  {
    const bool loopToStack = p->record && findLoopToStack(p->record->twins);
    if (loopToStack)
    {
      std::cerr << "ineffective proof solution\n";
    }
    if ((! p->record) || (! p->flags.isSet(MoveFlags::Solved)))
    {
      csaShow(std::cerr, p->move);
      std::cerr << "\nUnexamined move in proof tree?\n";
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
    const int tree_size_before = visited.size();
    const int leaf_size_before = getLeaves();

    PathEncoding newPath(path, p->move);
    const HashKey newKey = key.newHashWithMove(p->move);
    analyzerStack.push_back(CheckStackEntry(&*p, "P-OR ", p->record, 
					    newKey, newPath));
    ProofTreeTraverser::orNode(p->move, p->record, newKey, newPath);
    analyzerStack.pop_back();

    writer.decDepth();
    const int tree_size_after = visited.size();
    const int leaf_size_after = getLeaves();
    writer.showMove(record, *p, tree_size_after - tree_size_before,
		    leaf_size_after - leaf_size_before);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
