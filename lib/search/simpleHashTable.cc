/* simpleHashTable.cc
 */
#include "osl/search/simpleHashTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/container/generalSimpleHashTable.tcc"
#include <iostream>

namespace osl
{
  template class GeneralSimpleHashTable <SimpleHashRecord>;
  namespace search
  {
    BOOST_STATIC_ASSERT(sizeof(SimpleHashRecord) < 128);
  } // namespace search
} // namespace osl
  
osl::search::SimpleHashTable::
SimpleHashTable(unsigned int capacity, int minimum_recordlimit, bool v) 
  : GeneralSimpleHashTable<SimpleHashRecord>(capacity),
    minimum_limit(minimum_recordlimit), verbose(v)
{
}

osl::search::SimpleHashTable::
~SimpleHashTable() 
{
  if (verbose)
    {
      std::cerr << "SimpleHashTable size: " << size() 
		<< ", cache hit " << table->numCacheHit
		<< ", table full " << table->numRecordAfterFull << "\n";
    }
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

bool osl::search::SimpleHashTable::
isVerbose() const
{
  return verbose;
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
