/* generalSimpleHashTable.cc
 */
#include "osl/container/generalSimpleHashTable.h"
#include "osl/hash/hashKey.h"
#include "osl/stl/hash_map.h"

template <typename Record>
struct osl::container::GeneralSimpleHashTable<Record>::Table 
  : public hash_map<HashKey, Record>
{
  /*
   * Object larger than 192 bytes will cause malloc at each allocation.
   */
  BOOST_STATIC_ASSERT(sizeof(Record) <= 192);
  /** icc のhash_map がcapacity を持っていなかった気がするので自分で持つ */
  const unsigned int capacity;
  int numCacheHit, numRecordAfterFull;

  Table(unsigned int c) : hash_map<HashKey, Record>(c), capacity(c), 
			  numCacheHit(0), numRecordAfterFull(0)
  {
  }
  ~Table()
  {
  }
  size_t size() const
  {
    return hash_map<HashKey, Record>::size();
  }
  Record *find(const HashKey& key)
  {
    typename hash_map<HashKey, Record>::iterator pos = hash_map<HashKey, Record>::find(key);
    if (pos == hash_map<HashKey, Record>::end())
      return 0;

    ++numCacheHit;
    return &pos->second;
  }
    
  Record *allocate(const HashKey& key)
  {
    const size_t currentSize = size();
    if (currentSize < capacity)
    {
      Record *record = &hash_map<HashKey, Record>::operator[](key);
      if (currentSize == size())
	++numCacheHit;
      return record;
    }
    // サイズを増やさないように探す
    Record *result = find(key);
    if ((result == 0) && (numRecordAfterFull++ == 0) && capacity)
    {
      throw TableFull();
    }
    return result;
  }
};

  
template <typename Record>
osl::container::GeneralSimpleHashTable<Record>::
GeneralSimpleHashTable(unsigned int capacity) 
  : table(new Table(capacity))
{
}
  
template <typename Record>
osl::container::GeneralSimpleHashTable<Record>::
~GeneralSimpleHashTable() {
}

template <typename Record>
void osl::container::GeneralSimpleHashTable<Record>::
clear()
{
  table->clear();
}

template <typename Record>
Record * 
osl::container::GeneralSimpleHashTable<Record>::
allocate(const HashKey& key)
{
  return table->allocate(key);
}

template <typename Record>
Record * 
osl::container::GeneralSimpleHashTable<Record>::
find(const HashKey& key)
{
  return table->find(key);
}

template <typename Record>
const Record * 
osl::container::GeneralSimpleHashTable<Record>::
find(const HashKey& key) const
{
  return table->find(key);
}

template <typename Record>
unsigned int osl::container::GeneralSimpleHashTable<Record>::
size() const
{
  return table->size();
}

template <typename Record>
unsigned int osl::container::GeneralSimpleHashTable<Record>::
capacity() const
{
  return table->capacity;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
