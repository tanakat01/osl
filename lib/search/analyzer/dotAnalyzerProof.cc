/* dotAnalyzerProof.cc
 */
#include "osl/search/analyzer/dotAnalyzerProof.h"
#include "osl/search/analyzer/dotWriter.h"
#include "osl/search/simpleHashTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/moveLogProb.h"
#include "osl/hashKey.h"
#include <iostream>
osl::search::analyzer::DotAnalyzerProof::
DotAnalyzerProof(const SimpleHashTable& t, std::ostream& o)
  : DotAnalyzer(t, o)
{
}

osl::search::analyzer::DotAnalyzerProof::
~DotAnalyzerProof()
{
}

void osl::search::analyzer::DotAnalyzerProof::
absoluteLowerBound(int bound, const HashKey& key, int limit,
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

  const MoveLogProbSet& moves = record->moves;
  const MoveLogProb& bestMove = record->bestMove;
  if (! moves.empty())
  {
    writer->showNode(key.isPlayerOfTurn(BLACK), record, limit, false);
    const Player turn = key.isPlayerOfTurn(BLACK) ? BLACK : WHITE;
    const bool or_node = (turn == BLACK);
    unsigned int num_drawn;
    for (MoveLogProbSet::const_iterator p=moves.begin();
	 p!=moves.end(); ++p)
    {
      assert(turn == getPlayer(p->getMove()));
      const HashKey newKey = key.newHashWithMove(p->getMove());
      if (p->getMove() == bestMove.getMove()) 
      {
	++num_drawn;
	absoluteLowerBound(bound, newKey, limit, record, bestMove);
      }
      else 
      {
	if (! record->hasAbsoluteLowerBound(turn, limit))
	{
	  if (! or_node)
	    std::cerr << "warning: proof failure\n";
	  continue;
	}
	if (record->absoluteLowerBound(turn) < bound)
	{
	  ++num_drawn;
	  absoluteLowerBound(bound, newKey, limit, record, *p);
	}
      }
    }
  }
  else
  {
    writer->showNodeQuiescence(key.isPlayerOfTurn(BLACK), record, limit, false);
  }
}

void osl::search::analyzer::DotAnalyzerProof::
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

  const MoveLogProbSet& moves = record->moves;
  const MoveLogProb& bestMove = record->bestMove;
  if (! moves.empty())
  {
    writer->showNode(key.isPlayerOfTurn(BLACK), record, limit, false);
    for (MoveLogProbSet::const_iterator p=moves.begin();
	 p!=moves.end(); ++p)
    {
      assert(key.isPlayerOfTurn(BLACK)
	     == (getPlayer(p->getMove()) == BLACK));
      const HashKey newKey = key.newHashWithMove(p->getMove());
      if (p->getMove() == bestMove.getMove())
	visit(newKey, limit, record, bestMove);
      else
	visit(newKey, limit, record, *p);
    }
  }
  else
  {
    writer->showNodeQuiescence(key.isPlayerOfTurn(BLACK), record, limit, false);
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

void osl::search::analyzer::DotAnalyzerProof::
visitQuiescence(const HashKey& key, int id,
		const SimpleHashRecord *from, const Move move) const
{
  const SimpleHashRecord *record = table.find(key);
  if (! record) 
    return;
  
  assert(move);
  if (from) 
    writer->showArc(from, record, MoveLogProb(move,id), false);
  writer->showNodeQuiescence(key.isPlayerOfTurn(BLACK), record, 0, false);

  const QuiescenceRecord& qrecord = record->qrecord;
  for (size_t i=0; i<qrecord.moves.size(); ++i)
  {
    const Move move = qrecord.moves[i];
    assert(key.isPlayerOfTurn(BLACK)
	   == (getPlayer(move) == BLACK));
    const HashKey newKey = key.newHashWithMove(move);
    visitQuiescence(newKey, i, record, move);
  }
}

void osl::search::analyzer::DotAnalyzerProof::
analyzeQuiescence(const HashKey& root) const
{
  MoveLogProb dummy;
  visit(root, 0, 0, dummy);
}

void osl::search::analyzer::DotAnalyzerProof::
analyze(const HashKey& key, int limit) const
{
  MoveLogProb dummy;
  visit(key, limit, 0, dummy);
}

void osl::search::analyzer::DotAnalyzerProof::
analyze(const HashKey& root, int limit, const Move *first, const Move *last) const
{
  const SimpleHashRecord *record = table.find(root);
  if (! record) 
    return;
  writer->showNode(root.isPlayerOfTurn(BLACK), record, limit, true);
  HashKey key = root;
  for (; first != last; ++first) 
  {
    key = key.newHashWithMove(*first);
    const SimpleHashRecord *nextRecord = table.find(key);
    if (! nextRecord) 
      break;
    MoveLogProb ml(*first, -1);
    const MoveLogProbSet& moves = record->moves;
    for (MoveLogProbSet::const_iterator p=moves.begin();
	 p!=moves.end(); ++p)
    {
      if (p->getMove() == *first)
	ml = *p;
    }
    writer->showArc(record, nextRecord, ml, true);
    record = nextRecord;
    writer->showNode(key.isPlayerOfTurn(BLACK), record, limit, true);
  }

  analyze(root, limit);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
