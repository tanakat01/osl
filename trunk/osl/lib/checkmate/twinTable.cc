#include "osl/checkmate/twinTable.h"
#include "osl/checkmate/twinList.h"
#include "osl/stl/hash_set.h"

namespace osl
{
  namespace checkmate
  {
    static const int initial_capacity = 100;
    struct TwinPathHash
    {
      unsigned long operator()(const TwinEntry& e) const
      {
	return e.path.getPath();
      }
    };
    struct TwinPathEqual
    {
      bool operator()(const TwinEntry& l, const TwinEntry& r) const
      {
	return l.path == r.path;
      }
    };

    typedef hash_set<TwinEntry,TwinPathHash,TwinPathEqual> hash_set_t;

    struct TwinTable::Table : public hash_set_t
    {
      explicit Table(size_t capacity) : hash_set_t(capacity)
      {
      }
    };
  } // namespace checkmate
} // namespace osl

osl::checkmate::  
TwinTable::TwinTable() : table(new Table(initial_capacity))
{
}

osl::checkmate::  
TwinTable::~TwinTable()
{
}

void osl::checkmate::
TwinTable::addTwin(const TwinEntry& e)
{
  assert(table->find(e) == table->end());
  table->insert(e);
}

void osl::checkmate::  
TwinTable::clearTwins()
{
  table->clear();
}

const osl::checkmate::TwinEntry * osl::checkmate::  
TwinTable::findTwin(const PathEncoding& key) const
{
  Table::const_iterator it=table->find(TwinEntry(key, CheckMove())); // ちょっと無駄
  if (it==table->end()) 
    return 0;
  return &*it;
}

size_t osl::checkmate::  
TwinTable::size() const
{
  return table->size();
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
