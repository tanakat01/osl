/* dotAnalyzer.cc
 */
#include "osl/search/dotAnalyzer.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/search/simpleHashTable.h"
#include "osl/hashKey.h"
#include <boost/format.hpp>
#include <iostream>
#include <sstream>
#include <cassert>

osl::search::DotAnalyzer::
DotAnalyzer(const SimpleHashTable& t, std::ostream& o)
    : table(t), os(o)
{
  os << "digraph OSL_DotAnalyzer {\n";
}

osl::search::DotAnalyzer::
~DotAnalyzer()
{
  os << "}\n" << std::flush;
}


void osl::search::DotAnalyzer::
visit(const HashKey& key, int depth,
      const SimpleHashRecord *from, const MoveLogProb& move) const
{
  os << "// " << depth << " " << from << " " << move << "\n";
  const SimpleHashRecord *record = table.find(key);
  if (! record) 
    return;
  
  if (from) 
    showArc(from, record, move);
  
  showNode(record, depth);
  if (depth < 1)
    return;

  const MoveLogProbSet& moves = record->moves;
  os << "// moves " << moves.size() << "\n";
  for (MoveLogProbSet::const_iterator p=moves.begin();
       p!=moves.end(); ++p)
  {
    const HashKey& newKey = key.newHashWithMove(p->getMove());
    visit(newKey, depth-1, record, *p);
  }
}

void osl::search::DotAnalyzer::
analyze(const HashKey& key, int depth) const
{
  MoveLogProb dummy;
  visit(key, depth, 0, dummy);
}

void osl::search::DotAnalyzer::
showNode(const SimpleHashRecord *record, int depth) const
{
  assert(record);
  os << (boost::format("N%x [label=\"d=%d\\n%d(%d)<%d(%d)\",shape=box]\n")
	 % record % depth 
	 % record->lowerBound
	 % record->lowerLimit
	 % record->upperBound
	 % record->upperLimit);
}

void osl::search::DotAnalyzer::
showArc(const SimpleHashRecord *from, const SimpleHashRecord *to,
	const MoveLogProb& move) const
{
  assert(from);
  assert(to);
  std::stringstream ss;
  csaShow(ss, move.getMove());
  os << (boost::format("N%x -> N%x [label=\"%s (%d)\", style=bold]\n")
	 % from % to % ss.str() % move.getLogProb());
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
