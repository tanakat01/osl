/* dotAnalyzerProof.cc
 */
#include "osl/search/analyzer/dotAnalyzerProof.h"
#include "osl/search/analyzer/dotWriter.h"
#include "osl/search/simpleHashTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/hash/hashKey.h"
#include "osl/moveLogProb.h"
#include <iostream>
#include <sstream>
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
  
  const Player turn = key.isPlayerOfTurn(BLACK) ? BLACK : WHITE;
  const bool or_node = ((turn == BLACK) ^ is_lower); // parent is or node
  if (move.validMove()) 
  {
    limit -= move.getLogProb();
    if (limit < 0)
      return;
  }

  const SearchMoveSet& moves = record->moves;
  LogWriter::NodeType type = LogWriter::NORMAL;
  int new_bound = bound;
  if (is_lower) 
  {
    if (! (record->hasAbsoluteLowerBound(turn, limit)
	   && (record->absoluteLowerBound(turn) >= bound)))
    {
      if (moves.empty() || or_node)
	return;
      std::cerr << "warning: lower bound proof failure at " 
		<< depth << " " << record << "\n";
      type = LogWriter::ABNORMAL;
    }
    else
    {
      new_bound = record->absoluteLowerBound(turn);
    }
  }
  else
  {
    if (! (record->hasAbsoluteUpperBound(turn, limit)
	   && (record->absoluteUpperBound(turn)-1 <= bound)))
    {
      if (moves.empty() || or_node || (depth == 1))
	return;
      std::cerr << "warning: upper bound proof failure at " 
		<< depth << " " << record << "\n";
      type = LogWriter::ABNORMAL;
    }
    else
    {
      new_bound = record->absoluteUpperBound(turn)-1;
    }
  }
  
  const MoveLogProb& bestMove = record->bestMove.moveLogProb();
  if (! moves.empty())
  {
    {
      std::stringstream debug;
      debug << depth << " " << (or_node ? "or" : "and") 
	    << (is_lower ? " > " : " < ") << bound << " -> " << new_bound;
      writer->showComment(debug.str().c_str());
    }
    if (from) 
      writer->showArc(from, record, move, false);
    writer->showNode(key.isPlayerOfTurn(BLACK), record, limit, type);
    if (type == LogWriter::ABNORMAL)
      return;
    bound = new_bound;
    
    for (SearchMoveSet::const_iterator p=moves.begin();
	 p!=moves.end(); ++p)
    {
      assert(turn == p->getMove().player());
      const HashKey newKey = key.newHashWithMove(p->getMove());
      if (p->getMove() == bestMove.getMove()) 
      {
	// assume best move meets bounding condition
	absoluteBound(depth+1, is_lower, bound, newKey, limit, record, bestMove);
      }
      else 
      {
	absoluteBound(depth+1, is_lower, bound, newKey, limit, record, 
		      p->moveLogProb());
      }
    }
  }
  else
  {
#ifdef WRITE_QUIESCENCE
    // fixme
    if (from) 
      writer->showArc(from, record, move, false);
    writer->showNodeQuiescence(key.isPlayerOfTurn(BLACK), record, limit, false);
#endif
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
  const bool is_black_turn = key.isPlayerOfTurn(BLACK);
  const int bound = (is_black_turn ? record->lowerBound : record->upperBound);
  const int bound_minus_one = bound - 1;
  MoveLogProb dummy;
  absoluteBound(0, true,  (is_black_turn ? bound : bound_minus_one), 
		key, limit, 0, dummy);
  absoluteBound(0, false, (is_black_turn ? bound_minus_one : bound), 
		key, limit, 0, dummy);
}

void osl::search::analyzer::DotAnalyzerProof::
analyze(const HashKey& root, int limit, const Move *first, const Move *last) const
{
  // DotAnalyzerAll と重複コード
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
