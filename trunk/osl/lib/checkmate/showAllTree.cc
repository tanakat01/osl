/* showAllTree.cc
 */
#include "osl/checkmate/showAllTree.h"
#include "osl/checkmate/treeWriter.h"
#include "osl/checkmate/recordSet.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/sameBoardList.h"
#include "osl/moveVector.h"
#include <map>

namespace osl
{
  namespace checkmate
  {
    typedef std::multimap<int, const CheckMove*> CheckMoveMap;
  }
}

osl::checkmate::
ShowAllTree::ShowAllTree(std::ostream& o, int m, bool e, bool s)
  : os(o), maxDepth(m), expandFinalState(e), showTerminalMoves(s)
{
}

bool osl::checkmate::
ShowAllTree::isTerminal(const CheckHashRecord *record)
{
  return (! record) 
    || (record->needMoveGeneration()
#if 0
	&& record->twins.empty()
#endif
	&& ((!record->sameBoards) || (record->sameBoards->size() == 1)))
    ;
}

void osl::checkmate::
ShowAllTree::showOutline(const CheckHashRecord *record) const
{
  TreeStreamWriter writer(&os, false);
  show(writer, record);
}

void osl::checkmate::
ShowAllTree::showDot(const CheckHashRecord *record, size_t threshold) const
{
  DotWriter writer(os, threshold);
  show(writer, record);
}

void osl::checkmate::
ShowAllTree::show(TreeWriter& writer, const CheckHashRecord *record) const
{
  RecordSet visited;
  writer.incDepth();
  if (! record)
  {
    writer.writeln("null tree");
  }
  else
  {
    writer.showRecord(record);
    show(record, writer, visited);
  }
  writer.decDepth();
}

void osl::checkmate::
ShowAllTree::show(const CheckHashRecord *record, 
		  TreeWriter& writer, RecordSet& visited) const
{
  if (! visited.insert(record).second)
  {
    writer.writeln("(confluence)");
    if (! record->isConfluence)
      writer.writeln(" not recognized !!");
    return;
  }
  if ((! expandFinalState) 
      && (isFinal(record->proofDisProof)
	  || (! record->twins.empty())))
  {
    // writer.writeln("final");
    return;
  }
  writer.incDepth();
  if (/*writer.getDepth()*/
    record->distance < maxDepth)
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
      writer.showMove(record, *p->second);
      show(p->second->record, writer, visited);
    }
  }
  writer.decDepth();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
