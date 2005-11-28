/* historyTable.cc
 */
#include "osl/search/historyTable.h"
#include "osl/stl/hash_map.h"
#include <map>
#include <cmath>
#include <iostream>

namespace osl
{
  namespace stl
  {
    template <> struct hash<Move>
    {
      unsigned long operator()(Move m) const
      {
	return ::__gnu_cxx::hash<int>()(m.intValue());
      }
    };
  }
}

struct osl::search::HistoryTable::Table
  : osl::hash_map<Move,double>
{
  double total;
  Table() : total(0.0)
  {
  }
};

osl::search::
HistoryTable::HistoryTable()
  : table(new Table)
{
}

osl::search::
HistoryTable::~HistoryTable()
{
}

void osl::search::
HistoryTable::clear()
{
  table->clear();
  table->total = 0.0;
}

void osl::search::
HistoryTable::setMove(int depth_left, Move best_move)
{
  const double count = depth_left*depth_left;
  (*table)[best_move] += count;
  table->total += count;
}

void osl::search::
HistoryTable::getMoves(MoveLogProbVector& moves) const
{
  moves.clear();
  typedef std::multimap<int, Move> sorter_t;
  sorter_t sorter;
  for (Table::const_iterator p=table->begin(); p!=table->end(); ++p)
  {
    const int logp = this->logp(p->first);
    sorter.insert(std::make_pair(logp, p->first));    
  }
  for (sorter_t::const_iterator p=sorter.begin(); 
       p!=sorter.end() && moves.size() < moves.capacity(); ++p)
  {
    moves.push_back(MoveLogProb(p->second, p->first));
  }
}

int osl::search::
HistoryTable::logp(double p)
{
  return static_cast<int>(-log(p)/log(2.0)*100);
}

int osl::search::
HistoryTable::logp(Move move) const
{
  Table::const_iterator p = table->find(move);
  if (p == table->end())
    return 2000;
  return std::max(50,logp(sqrt(p->second) / sqrt(table->total)));
}

void osl::search::
HistoryTable::dump(std::ostream& os) const
{
  MoveLogProbVector moves;
  getMoves(moves);
  for (MoveLogProbVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
  {
    os << p->getLogProb() << " " << p->getMove() << "\n";
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
