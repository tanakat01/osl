/* simpleHashTable.cc
 */
#include "osl/search/simpleHashTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/moveLogProb.h"
#include "osl/hashKeyEqual.h"
#include "osl/evalTraits.h"
#include "osl/stl/hash_map.h"


namespace osl
{
  namespace search
  {
    BOOST_STATIC_ASSERT(sizeof(SimpleHashRecord) < 128);
    
    typedef hash_map<HashKey,SimpleHashRecord,hash<HashKey>,HashKeyEqual> hash_map_t;

    class SimpleHashTable::Table : public hash_map_t
    {
      int minimumRecordLimit;
    public:
      /** icc のhash_map がcapacity を持っていなかった気がするので自分で持つ */
      const unsigned int capacity;
      int numCacheHit, numRecordAfterFull;
      bool verboseDestructor;
    
      Table(unsigned int c) : hash_map_t(c),
			      minimumRecordLimit(0), capacity(c), 
			      numCacheHit(0), numRecordAfterFull(0),
			      verboseDestructor(true)
      {
      }
      ~Table()
      {
	if (verboseDestructor)
	{
	  std::cerr << "SimpleHashTable size: " << size() 
		    << ", cache hit " << numCacheHit
		    << ", table full " << numRecordAfterFull << "\n";
	}
      }
      void setVerbose(bool v) { verboseDestructor = v; }
      void setMinimumRecordLimit(int m)
      {
	minimumRecordLimit = m;
      }
      int getMinimumRecordLimit() const { return minimumRecordLimit; }
    
      SimpleHashRecord *find(const HashKey& key)
      {
	iterator pos = hash_map_t::find(key);
	if (pos == end())
	  return 0;

	++numCacheHit;
	return &pos->second;
      }
    
      SimpleHashRecord *allocate(const HashKey& key, int limit)
      {
	if (limit < getMinimumRecordLimit())
	  return find(key);
	const size_t currentSize = size();
	if (currentSize < capacity)
	{
	  SimpleHashRecord *record = &operator[](key);
	  if (currentSize == size())
	    ++numCacheHit;
	  return record;
	}
	// サイズを増やさないように探す
	SimpleHashRecord *result = find(key);
	if ((result == 0) && (numRecordAfterFull++ == 0) && capacity)
	{
	  std::cerr << "table full!\n";
	  throw TableFull();
	}
	return result;
      }
    };
  } // namespace search
} // namespace osl
  
osl::search::SimpleHashTable::
SimpleHashTable(unsigned int capacity, int minimumRecordLimit, bool verboseDestructor) 
  : table(new Table(capacity))
{
  table->setMinimumRecordLimit(minimumRecordLimit);
  table->setVerbose(verboseDestructor);
}
  
osl::search::SimpleHashTable::
~SimpleHashTable() {
}

void osl::search::SimpleHashTable::
clear()
{
  table->clear();
}
void osl::search::SimpleHashTable::
setMinimumRecordLimit(int newLimit)
{
  table->setMinimumRecordLimit(newLimit);
}
int osl::search::SimpleHashTable::
getMinimumRecordLimit() const
{
  return table->getMinimumRecordLimit();
}

osl::search::SimpleHashRecord * 
osl::search::SimpleHashTable::
allocate(const HashKey& key, int limit)
{
  return table->allocate(key, limit);
}

osl::search::QuiescenceRecord *
osl::search::SimpleHashTable::
allocate(const HashKey& key)
{
  SimpleHashRecord *record = allocate(key, 0);
  if (record)
    return &record->qrecord;
  else
    return 0;
}

osl::search::SimpleHashRecord * 
osl::search::SimpleHashTable::
find(const HashKey& key)
{
  return table->find(key);
}

const osl::search::SimpleHashRecord * 
osl::search::SimpleHashTable::
find(const HashKey& key) const
{
  return table->find(key);
}

unsigned int osl::search::SimpleHashTable::
size() const
{
  return table->size();
}

unsigned int osl::search::SimpleHashTable::
capacity() const
{
  return table->capacity;
}

bool osl::search::SimpleHashTable::
isVerbose() const
{
  return table->verboseDestructor;
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
