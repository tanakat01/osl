/* dominanceTable.cc
 */
#include "osl/checkmate/dominanceTable.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/sameBoardList.h"
#include "osl/stat/histogram.h"
#include "osl/hashKey.h"
#include <algorithm>
#if __GNUG__ >= 3
#  include <ext/hash_map>
   using namespace __gnu_cxx;
#else
#  include <hash_map>
#endif
#include <iostream>

namespace osl
{
  namespace checkmate
  {
    static const int initial_capacity = 1000000;
#ifdef FAST_INT64
    struct BoardKey
    {
      CArray<unsigned int,1> v;
      BoardKey(const HashKey& key)
      {
	v[0] = key.value(0);
      }
    };
    inline bool operator==(const BoardKey& l, const BoardKey& r)
    {
      return l.v[0] == r.v[0];
    }
#else
    struct BoardKey
    {
      CArray<unsigned int,2> v;
      BoardKey(const HashKey& key)
      {
	v[0] = key.value(0);
	v[1] = key.value(1);
      }
    };
    inline bool operator==(const BoardKey& l, const BoardKey& r)
    {
      return (l.v[0] == r.v[0]) 
	  && (l.v[1] == r.v[1]);
    }
#endif
  } // namespace checkmate
} // namespace osl

namespace __gnu_cxx
{
  template<>
  struct hash<osl::checkmate::BoardKey>
  {
    unsigned long operator()(const osl::checkmate::BoardKey& h) const{
      return h.v[0];
    }
  };
}

typedef hash_map<osl::checkmate::BoardKey,osl::checkmate::SameBoardList> hash_map_t;
struct osl::checkmate::DominanceTable::Table : public hash_map_t
{
  explicit Table(size_t capacity) : hash_map_t(capacity)
  {
  }
};

osl::checkmate::  
DominanceTable::DominanceTable(Player a)
  : table(new Table(initial_capacity)), attacker(a), 
    rootNode(new CheckHashRecord)
{
}
osl::checkmate::  
DominanceTable::~DominanceTable()
{
#ifdef CHECKMATE_DEBUG
  confirmNoVisitedRecords();
#endif
#ifdef DOMINANCETABLE_SHOW_STAT
  if (! table->empty())
  {
    stat::Histogram h(1,100);
    for (Table::iterator p=table->begin(); p!=table->end(); ++p)
    {
      h.add(p->second.size());
    }
    h.show(std::cerr);
  }
#endif
}

osl::checkmate::CheckHashRecord * osl::checkmate::  
DominanceTable::find(const HashKey& key)
{
  Table::iterator p=table->find(key);
  if (p==table->end()) 
    return 0;
  return p->second.find(key.blackStand());
}
  
osl::checkmate::CheckHashRecord * osl::checkmate::  
DominanceTable::allocate(const HashKey& key, const PathEncoding& path)
{
  size_t newlyAllocated = 0;
  if (attacker == BLACK)
    return (*table)[key].allocate<BLACK>(key.blackStand(), path, newlyAllocated);
  else
    return (*table)[key].allocate<WHITE>(key.blackStand(), path, newlyAllocated);
}

void osl::checkmate::  
DominanceTable::clear()
{
  table->clear();
}

const osl::checkmate::CheckHashRecord * osl::checkmate::  
DominanceTable::find(const HashKey& key) const
{
  Table::const_iterator p=table->find(key);
  if (p==table->end()) 
    return 0;
  return p->second.find(key.blackStand());
}
size_t osl::checkmate::  
DominanceTable::size() const
{
  return table->size();
}

void osl::checkmate::  
DominanceTable::confirmNoVisitedRecords() const
{
  int visited = 0;
  for (Table::const_iterator p=table->begin(); p!=table->end(); ++p)
  {
    const int curVisited = p->second.confirmNoVisitedRecords();
    if (curVisited)
      std::cerr << p->first.v[0] 
#ifdef HASH_KEY_128_BIT
		  << " " << p->first.v[1] 
#endif
		  << "\n";
    visited += curVisited;
  }
  if (visited)
  {
    std::cerr << "DominanceTable::confirmNoVisitedRecords " 
	      << visited << " visited nodes found\n";
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
