/* dotAnalyzerAll.cc
 */
#include "osl/search/analyzer/dotAnalyzerAll.h"
#include "osl/search/analyzer/dotWriter.h"
#include "osl/search/simpleHashTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/hash/hashKey.h"
#include "osl/moveLogProb.h"

osl::search::analyzer::DotAnalyzerAll::
DotAnalyzerAll(const SimpleHashTable& t, std::ostream& o)
  : DotAnalyzer(t, o)
{
}

osl::search::analyzer::DotAnalyzerAll::
~DotAnalyzerAll()
{
}


void osl::search::analyzer::DotAnalyzerAll::
visit(const HashKey& key, int limit,
      const SimpleHashRecord *from, const MoveLogProb& move) const
{
  const SimpleHashRecord *record = table.find(key);
  if (! record) 
    return;
  
  if (move.validMove()) 
  {
    limit -= move.getLogProb();
    if (limit < 0)
      return;
  }
  if (from) 
    writer->showArc(from, record, move, false);

  const SearchMoveSet& moves = record->moves;
  const MoveLogProb& bestMove = record->bestMove.moveLogProb();
  if (! moves.empty())
  {
    writer->showNode(key.isPlayerOfTurn(BLACK), record, limit, 
		     LogWriter::NORMAL);
    for (SearchMoveSet::const_iterator p=moves.begin();
	 p!=moves.end(); ++p)
    {
      assert(key.isPlayerOfTurn(BLACK)
	     == (p->getMove().player() == BLACK));
      const HashKey newKey = key.newHashWithMove(p->getMove());
      if (p->getMove() == bestMove.getMove())
	visit(newKey, limit, record, bestMove);
      else
	visit(newKey, limit, record, p->moveLogProb());
    }
  }
  else
  {
    writer->showNodeQuiescence(key.isPlayerOfTurn(BLACK), record, limit, 
			       LogWriter::NORMAL);
#if 0
    const QuiescenceRecord& qrecord = record->qrecord;
    for (size_t i=0; i<qrecord.moves.size(); ++i)
    {
      const Move move = qrecord.moves[i];
      assert(key.isPlayerOfTurn(BLACK)
	     == (getPlayer(move) == BLACK));
      const HashKey newKey = key.newHashWithMove(move);
      visitQuiescence(newKey, limit, record, move);
    }
#endif
  }
}

void osl::search::analyzer::DotAnalyzerAll::
visitQuiescence(const HashKey& key, int id,
		const SimpleHashRecord *from, const Move move) const
{
  const SimpleHashRecord *record = table.find(key);
  if (! record) 
    return;
  
  if (from) 
  {
    assert(! move.isPass());
    writer->showArc(from, record, MoveLogProb(move,id), false);
  }
  writer->showNodeQuiescence(key.isPlayerOfTurn(BLACK), record, 0, 
			     LogWriter::NORMAL);

  const QuiescenceRecord& qrecord = record->qrecord;
  for (size_t i=0; i<qrecord.moves.size(); ++i)
  {
    const Move move = qrecord.moves[i];
    assert(key.isPlayerOfTurn(BLACK)
	   == (move.player() == BLACK));
    const HashKey newKey = key.newHashWithMove(move);
    visitQuiescence(newKey, i, record, move);
  }
}

void osl::search::analyzer::DotAnalyzerAll::
analyzeQuiescence(const HashKey& root) const
{
  visitQuiescence(root, 0, 0, Move::PASS());
}

void osl::search::analyzer::DotAnalyzerAll::
analyze(const HashKey& key, int limit) const
{
  MoveLogProb dummy;
  visit(key, limit, 0, dummy);
}

void osl::search::analyzer::DotAnalyzerAll::
analyze(const HashKey& root, int limit, const Move *first, const Move *last) const
{
  const SimpleHashRecord *record = table.find(root);
  if (! record) 
    return;
  writer->showNode(root.isPlayerOfTurn(BLACK), record, limit, 
		   LogWriter::IMPORTANT);
  HashKey key = root;
  for (; first != last; ++first) 
  {
    key = key.newHashWithMove(*first);
    const SimpleHashRecord *nextRecord = table.find(key);
    if (! nextRecord) 
      break;
    MoveLogProb ml(*first, -1);
    const SearchMoveSet& moves = record->moves;
    for (SearchMoveSet::const_iterator p=moves.begin();
	 p!=moves.end(); ++p)
    {
      if (p->getMove() == *first)
	ml = p->moveLogProb();
    }
    writer->showArc(record, nextRecord, ml, true);
    record = nextRecord;
    writer->showNode(key.isPlayerOfTurn(BLACK), record, limit,
		     LogWriter::IMPORTANT);
  }

  analyze(root, limit);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
