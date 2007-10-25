/* simpleHashTable.cc
 */
#include "osl/search/simpleHashTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/search/analyzer/recordSet_.h"
#include "osl/container/generalSimpleHashTable.tcc"
#include <iostream>

namespace osl
{
  template class container::GeneralSimpleHashTable <SimpleHashRecord>;
} // namespace osl
  
osl::search::SimpleHashTable::
SimpleHashTable(unsigned int capacity, int minimum_recordlimit, int v) 
  : GeneralSimpleHashTable<SimpleHashRecord>(capacity),
    minimum_limit(minimum_recordlimit), verbose(v)
{
}

osl::search::SimpleHashTable::
~SimpleHashTable() 
{
  if (verbose > 1 && size())
  {
    std::cerr << "SimpleHashTable size: " << size() 
	      << ", cache hit " << table->num_cache_hit
	      << ", table full " << table->num_record_after_full << "\n";
  }
}

void osl::search::SimpleHashTable::
setVerbose(int v)
{
  verbose = v;
}

void osl::search::SimpleHashTable::
setMinimumRecordLimit(int new_limit)
{
  minimum_limit = new_limit;
}

int osl::search::SimpleHashTable::
minimumRecordLimit() const
{
  return minimum_limit;
}

osl::search::SimpleHashRecord * 
osl::search::SimpleHashTable::
allocate(const HashKey& key, int limit)
{
  if (limit < minimumRecordLimit())
    return find(key);
  return GeneralSimpleHashTable <SimpleHashRecord>::allocate (key);
}

int osl::search::SimpleHashTable::
verboseLevel() const
{
  return verbose;
}

osl::search::SimpleHashRecord* osl::search::SimpleHashTable::
migrate(const HashKey& root, int max_depth, int min_limit,
	SimpleHashTable& out) const
{
  const SimpleHashRecord *original = find(root);
  if (original == 0)
    return 0;
  const int target_limit
    = std::max(original->lowerLimit(), original->upperLimit());
  if (target_limit < min_limit)
    return 0;
  SimpleHashRecord *copy = out.find(root);
  if (copy)			// already recorded
    return copy;
  copy = out.allocate(root, target_limit);
  if (! copy)
    return 0;
  copy->copyFrom(*original);
  if (max_depth > 0)
  {
    SearchMoveSet::const_range r(copy->moves());
    for (SearchMoveSet::const_iterator p=r.first; p!=r.last; ++p)
    {
      const HashKey next = root.newHashWithMove(p->getMove());
      p->record = migrate(next, max_depth - 1, min_limit, out);
    }
  }
  copy->fixBestMove();
  return copy;
}

bool osl::search::SimpleHashTable::
isConsistent() const
{
  for(size_t i=0;i<Table::DIVSIZE;i++){
    for (Table::const_iterator p=table->tables[i].begin(); 
	 p!=table->tables[i].end(); ++p)
    {
      const HashKey& key = p->first;
      const SimpleHashRecord& record = p->second;
      SearchMoveSet::const_range r(record.moves());
      for (SearchMoveSet::const_iterator q=r.first; q!=r.last; ++q)
      {
	if (q->record == 0)
	  continue;
	const HashKey next = key.newHashWithMove(q->getMove());
	if (q->record != find(next))
	  return false;
      }
    }
  }
  return true;
}

int osl::search::SimpleHashTable::
divSize() const
{
  return GeneralSimpleHashTable<SimpleHashRecord>::divSize();
}

void osl::search::SimpleHashTable::
getPV(const HashKey& root, MoveVector& out, size_t *quiesce_start) const
{
  analyzer::RecordSet dejavu;
  HashKey key = root;
  const SimpleHashRecord *record;
  while (true) {
    record = table->find(key);
    if (! record || dejavu.find(record) != dejavu.end()) {
      break;
    }
    const Move best_move = record->bestMove().getMove();
    if (best_move.isInvalid()) {
      break;
    }
    dejavu.insert(record);
    out.push_back(best_move);
    key = key.newHashWithMove(best_move);
  }
  if (! quiesce_start || ! record)
    return;
  *quiesce_start = out.size();
  while (true) {
    const Move best_move = record->qrecord.bestMove();
    if (best_move.isInvalid()) {
      break;
    }
    out.push_back(best_move);

    key = key.newHashWithMove(best_move);
    record = table->find(key);
    if (! record || dejavu.find(record) != dejavu.end()) {
      break;
    }
    dejavu.insert(record);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
