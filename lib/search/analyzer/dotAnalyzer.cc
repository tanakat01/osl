/* dotAnalyzer.cc
 */
#include "osl/search/analyzer/dotAnalyzer.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/search/simpleHashTable.h"
#include "osl/hashKey.h"
#include <boost/format.hpp>
#include <iostream>
#include <sstream>
#include <cassert>

#if __WORDSIZE == 64
#  define BOOST_FORMAT_BUG
#endif

osl::search::analyzer::DotAnalyzer::
DotAnalyzer(const SimpleHashTable& t, std::ostream& o)
    : table(t), os(o)
{
  os << "digraph OSL_DotAnalyzer {\n";
}

osl::search::analyzer::DotAnalyzer::
~DotAnalyzer()
{
  os << "}\n" << std::flush;
}


void osl::search::analyzer::DotAnalyzer::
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
  showNode(key.isPlayerOfTurn(BLACK), record, limit);

  const MoveLogProbSet& moves = record->moves;
  const MoveLogProb& bestMove = record->bestMove;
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

void osl::search::analyzer::DotAnalyzer::
analyze(const HashKey& key, int limit) const
{
  MoveLogProb dummy;
  visit(key, limit, 0, dummy);
}

void osl::search::analyzer::DotAnalyzer::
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


void osl::search::analyzer::DotAnalyzer::
showNode(bool blackTurn, const SimpleHashRecord *record,
	 int limit, const char *color) const
{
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
#ifdef BOOST_FORMAT_BUG
    range << (boost::format("%d(%d)") % lowerBound % lowerLimit);
#else
    range << lowerBound << "(" << lowerLimit << ")";
#endif
  }
  range << '<'; 
  if (upperLimit >= 0) 
  {
    ++bound;
#ifdef BOOST_FORMAT_BUG
    range << (boost::format("%d(%d)") % upperBound % upperLimit);
#else
    range << upperBound << "(" << upperLimit << ")";
#endif
  }
  if (! color) 
  {
    color = (bound == 2) ? "red" : "black";
  }
#ifdef BOOST_FORMAT_BUG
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
  assert(from);
  assert(to);
  std::stringstream move_string;
  csaShow(move_string, move.getMove());
  if (! color) 
  {
    color = (move.getLogProb() <= 100) ? "red" : "black";
  }
#ifdef BOOST_FORMAT_BUG
  os << (boost::format("N%x -> N%x [label=\"%s (%d)\", color=%s, style=bold]\n")
	 % from % to % move_string.str() % move.getLogProb() % color);
#else
  os << "N" << from <<  " -> N" << to << " [label=\"" << move_string.str()
     << " (" << move.getLogProb() << ")\", color=" << color
     << ", style=bold]\n";
#endif
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
