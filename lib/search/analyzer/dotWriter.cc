/* dotWriter.cc
 */
#include "osl/search/analyzer/dotWriter.h"
#include "osl/search/analyzer/recordSet.h"
#include "osl/search/simpleHashRecord.h"
#include <boost/format.hpp>
#include <sstream>
#include <iostream>
#include <cassert>

#define BOOST_FORMAT_BUG

osl::search::analyzer::DotWriter::
DotWriter(std::ostream& o)
    : written(new RecordSet()), os(o)
{
  os << "digraph OSL_DotWriter {\n";
}

osl::search::analyzer::DotWriter::
~DotWriter()
{
  os << "}\n" << std::flush;
}

void osl::search::analyzer::DotWriter::
showComment(const char *line) const
{
  os << "// " << line << "\n";
}

void osl::search::analyzer::DotWriter::
showNode(bool blackTurn, const SimpleHashRecord *record,
	 int limit, NodeType type) const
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
  const char *color = 0;
  switch (type)
  {
  case IMPORTANT:
    color = "blue";
    break;
  case ABNORMAL:
    color = "magenta";
    break;
  default:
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
void osl::search::analyzer::DotWriter::
showNodeQuiescence(bool blackTurn, const SimpleHashRecord *record,
		   int limit, NodeType type) const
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
  const char *color = 0;
  switch (type)
  {
  case IMPORTANT:
    color = "blue";
    break;
  case ABNORMAL:
    color = "magenta";
    break;
  default:
    color = (bound == 2) ? "burlywood" : "cyan";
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

void osl::search::analyzer::DotWriter::
showArc(const SimpleHashRecord *from, const SimpleHashRecord *to,
	const MoveLogProb& move, bool important) const
{
  if ((written->find(from) != written->end())
      && (written->find(to) != written->end()))
    return;
  assert(from);
  assert(to);
  std::stringstream move_string;
  csaShow(move_string, move.getMove());
  const char *color = 0;
  if (important)
    color = "blue";
  else
    color = (move.getLogProb() <= 100) ? "red" : "black";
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
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
