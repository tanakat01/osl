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
absoluteBound(unsigned int depth,
	      bool is_lower, int bound, const HashKey& key, int limit,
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
    const bool or_node = ((turn != BLACK) ^ is_lower);
    for (MoveLogProbSet::const_iterator p=moves.begin();
	 p!=moves.end(); ++p)
    {
      assert(turn == getPlayer(p->getMove()));
      const HashKey newKey = key.newHashWithMove(p->getMove());
      if (p->getMove() == bestMove.getMove()) 
      {
	// assume best move meets bounding condition
	absoluteBound(depth+1, is_lower, bound, newKey, limit, record, bestMove);
      }
      else 
      {
	if (is_lower) 
	{
	  if (! (record->hasAbsoluteLowerBound(turn, limit)
		 && (record->absoluteLowerBound(turn) >= bound)))
	  {
	    if (! or_node)
	      std::cerr << "warning: lower bound proof failure at " 
			<< depth << "\n";
	    continue;
	  }
	  absoluteBound(depth+1, is_lower, record->absoluteLowerBound(turn),
			newKey, limit, record, *p);
	}
	else
	{
	  if (! (record->hasAbsoluteUpperBound(turn, limit)
		 && (record->absoluteUpperBound(turn) <= bound)))
	  {
	    if (! or_node)
	      std::cerr << "warning: upper bound proof failure at " 
			<< depth << "\n";
	    continue;
	  }
	  absoluteBound(depth+1, is_lower, record->absoluteUpperBound(turn), 
			newKey, limit, record, *p);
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
analyzeQuiescence(const HashKey& root) const
{
  MoveLogProb dummy;
  analyze(root, 0);	// fixme
}

void osl::search::analyzer::DotAnalyzerProof::
analyze(const HashKey& key, int limit) const
{
  const SimpleHashRecord *record = table.find(key);
  if (! record) 
    return;
  const int bound = (key.isPlayerOfTurn(BLACK) 
		     ? record->lowerBound
		     : record->upperBound);
  std::cerr << "bound was " << bound << "\n";
  MoveLogProb dummy;
  absoluteBound(0, true, bound, key, limit, 0, dummy);
  // absoluteBound(0, false, bound, key, limit, 0, dummy);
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
