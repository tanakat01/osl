/* dotAnalyzer.cc
 */
#include "osl/search/analyzer/dotAnalyzer.h"
#include "osl/search/analyzer/recordSet.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/search/simpleHashTable.h"
#include "osl/hashKey.h"
#include <boost/format.hpp>
#include <iostream>
#include <sstream>
#include <cassert>

#define BOOST_FORMAT_BUG

/* ------------------------------------------------------------------------- */
osl::search::analyzer::DotAnalyzer::
DotAnalyzer(const SimpleHashTable& t, std::ostream& o)
    : table(t), written(new RecordSet()), os(o)
{
  os << "digraph OSL_DotAnalyzer {\n";
}

osl::search::analyzer::DotAnalyzer::
~DotAnalyzer()
{
  os << "}\n" << std::flush;
}

void osl::search::analyzer::DotAnalyzer::
showNode(bool blackTurn, const SimpleHashRecord *record,
	 int limit, const char *color) const
{
  if (written->find(record) != written->end())
    return;
  written->insert(record);
  assert(record);
  std::stringstream range;
  int lowerLimit = record->lowerLimit;
  int lowerBound = record->lowerBound;
  int upperLimit = record->upperLimit;
  int upperBound = record->upperBound;
  if (! blackTurn)
  {
    std::swap(lowerLimit, upperLimit);
    std::swap(lowerBound, upperBound);
  }
  int bound = 0;
  if (lowerLimit >= 0) 
  {
    ++bound;
#ifndef BOOST_FORMAT_BUG
    range << (boost::format("%d(%d)") % lowerBound % lowerLimit);
#else
    range << lowerBound << "(" << lowerLimit << ")";
#endif
  }
  range << '<'; 
  if (upperLimit >= 0) 
  {
    ++bound;
#ifndef BOOST_FORMAT_BUG
    range << (boost::format("%d(%d)") % upperBound % upperLimit);
#else
    range << upperBound << "(" << upperLimit << ")";
#endif
  }
  if (! color) 
  {
    color = (bound == 2) ? "red" : "black";
  }
  std::stringstream bestMove;
  csaShow(bestMove, record->bestMove.getMove());
#ifndef BOOST_FORMAT_BUG
  os << (boost::format("N%x [label=\"l=%d\\n%s\\n%s\",color=%s,shape=box]\n")
	 % record % limit % range.str() % bestMove.str()
	 % color);
#else
  os << "N" << record << " [label=\"l=" << limit << "\\n" << range.str() 
     << "\\n" << bestMove.str()
     << "\",color=" << color << ",shape=box]\n";
#endif
}

// TODO: 選手権後に showNode と共通部分をまとめる
void osl::search::analyzer::DotAnalyzer::
showNodeQuiescence(bool blackTurn, const SimpleHashRecord *record,
		   int limit, const char *color) const
{
  if (written->find(record) != written->end())
    return;
  written->insert(record);
  assert(record);
  const QuiescenceRecord *qrecord = &record->qrecord;
  std::stringstream range;
  int lowerLimit = qrecord->lowerDepth;
  int lowerBound = qrecord->lowerBound;
  int upperLimit = qrecord->upperDepth;
  int upperBound = qrecord->upperBound;
  if (! blackTurn)
  {
    std::swap(lowerLimit, upperLimit);
    std::swap(lowerBound, upperBound);
  }
  int bound = 0;
  if (lowerLimit >= 0) 
  {
    ++bound;
#ifndef BOOST_FORMAT_BUG
    range << (boost::format("%d(%d)") % lowerBound % lowerLimit);
#else
    range << lowerBound << "(" << lowerLimit << ")";
#endif
  }
  range << '<'; 
  if (upperLimit >= 0) 
  {
    ++bound;
#ifndef BOOST_FORMAT_BUG
    range << (boost::format("%d(%d)") % upperBound % upperLimit);
#else
    range << upperBound << "(" << upperLimit << ")";
#endif
  }
  if (! color) 
  {
    color = (bound == 2) ? "magenta" : "cyan";
  }
#ifndef BOOST_FORMAT_BUG
  os << (boost::format("N%x [label=\"l=%d\\n%s\",color=%s,shape=box]\n")
	 % record % limit % range.str() 
	 % color);
#else
  os << "N" << record << " [label=\"l=" << limit << "\\n" << range.str() 
     << "\",color=" << color << ",shape=box]\n";
#endif
}

void osl::search::analyzer::DotAnalyzer::
showArc(const SimpleHashRecord *from, const SimpleHashRecord *to,
	const MoveLogProb& move, const char *color) const
{
  if ((written->find(from) != written->end())
      && (written->find(to) != written->end()))
    return;
  assert(from);
  assert(to);
  std::stringstream move_string;
  csaShow(move_string, move.getMove());
  if (! color) 
  {
    color = (move.getLogProb() <= 100) ? "red" : "black";
  }
#ifndef BOOST_FORMAT_BUG
  os << (boost::format("N%x -> N%x [label=\"%s (%d)\", color=%s, style=bold]\n")
	 % from % to % move_string.str() % move.getLogProb() % color);
#else
  os << "N" << from <<  " -> N" << to << " [label=\"" << move_string.str()
     << " (" << move.getLogProb() << ")\", color=" << color
     << ", style=bold]\n";
#endif
}


/* ------------------------------------------------------------------------- */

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
    showArc(from, record, move);

  const MoveLogProbSet& moves = record->moves;
  const MoveLogProb& bestMove = record->bestMove;
  if (! moves.empty())
  {
    showNode(key.isPlayerOfTurn(BLACK), record, limit);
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
    showNodeQuiescence(key.isPlayerOfTurn(BLACK), record, limit);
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
  
  assert(move);
  if (from) 
    showArc(from, record, MoveLogProb(move,id));
  showNodeQuiescence(key.isPlayerOfTurn(BLACK), record, 0);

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

void osl::search::analyzer::DotAnalyzerAll::
analyzeQuiescence(const HashKey& root) const
{
  MoveLogProb dummy;
  visit(root, 0, 0, dummy);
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
  showNode(root.isPlayerOfTurn(BLACK), record, limit, "blue");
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
    showArc(record, nextRecord, ml, "blue");
    record = nextRecord;
    showNode(key.isPlayerOfTurn(BLACK), record, limit, "blue");
  }

  analyze(root, limit);
}

/* ------------------------------------------------------------------------- */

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
    showArc(from, record, move);

  const MoveLogProbSet& moves = record->moves;
  const MoveLogProb& bestMove = record->bestMove;
  if (! moves.empty())
  {
    showNode(key.isPlayerOfTurn(BLACK), record, limit);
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
    showNodeQuiescence(key.isPlayerOfTurn(BLACK), record, limit);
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
    showArc(from, record, MoveLogProb(move,id));
  showNodeQuiescence(key.isPlayerOfTurn(BLACK), record, 0);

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
  showNode(root.isPlayerOfTurn(BLACK), record, limit, "blue");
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
    showArc(record, nextRecord, ml, "blue");
    record = nextRecord;
    showNode(key.isPlayerOfTurn(BLACK), record, limit, "blue");
  }

  analyze(root, limit);
}



/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
