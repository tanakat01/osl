#include "osl/trace.h"
OSL_TRACE;

/* simpleHashTable.cc
 */
#include "osl/search/simpleHashTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/generalSimpleHashTable.tcc"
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
SimpleHashTable(unsigned int capacity, int minimumRecordLimit, bool verboseDestructor) 
  : GeneralSimpleHashTable<SimpleHashRecord>(capacity),
    limit(0), verbose(verboseDestructor)
{
}

osl::search::SimpleHashTable::
~SimpleHashTable() {
  if (verbose)
    {
      std::cerr << "SimpleHashTable size: " << size() 
		<< ", cache hit " << table->numCacheHit
		<< ", table full " << table->numRecordAfterFull << "\n";
    }
}

void osl::search::SimpleHashTable::
setMinimumRecordLimit(int newLimit)
{
  limit = newLimit;
}

int osl::search::SimpleHashTable::
getMinimumRecordLimit() const
{
  return limit;
}

osl::search::SimpleHashRecord * 
osl::search::SimpleHashTable::
allocate(const HashKey& key, int limit)
{
  if (limit < getMinimumRecordLimit())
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
