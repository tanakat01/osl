/* generalSimpleHashTable.cc
 */
#include "osl/container/generalSimpleHashTable.h"
#include "osl/hash/hashKey.h"
#include "osl/stl/hash_map.h"
#ifdef OSL_SMP
#  include "osl/misc/lightMutex.h"
#endif

template <typename Record>
struct osl::container::GeneralSimpleHashTable<Record>::Table 
  : public hash_map<HashKey, Record>
{
  // Object larger than 192 bytes will cause malloc at each allocation.
  // in USE_GPL_POOL_ALLOCATOR
  BOOST_STATIC_ASSERT(sizeof(Record) <= 192);
  /** icc のhash_map がcapacity を持っていなかった気がするので自分で持つ */
  const unsigned int capacity;
  int numCacheHit, numRecordAfterFull;
  typedef hash_map<HashKey, Record> base_t;
#ifdef OSL_SMP
  typedef osl::misc::LightMutex Mutex;
  Mutex mutex;
#endif
  Table(unsigned int c) 
    : base_t(c), capacity(c), numCacheHit(0), numRecordAfterFull(0)
  {
  }
  ~Table()
  {
  }
  void clear()
  {
#ifdef OSL_SMP
    Mutex::scoped_lock lk(mutex);
#endif
    base_t::clear();
    numCacheHit = 0;
    numRecordAfterFull = 0;
  }
  size_t size() const
  {
    return base_t::size();
  }
private:
  Record *findInLock(const HashKey& key)
  {
    typename base_t::iterator pos = base_t::find(key);
    if (pos == base_t::end())
      return 0;

    ++numCacheHit;
    return &pos->second;
  }
public:
  Record *find(const HashKey& key)
  {
#ifdef OSL_SMP
    Mutex::scoped_lock lk(mutex);
#endif
    return findInLock(key);
  }
    
  Record *allocate(const HashKey& key)
  {
#ifdef OSL_SMP
    Mutex::scoped_lock lk(mutex);
#endif
    const size_t currentSize = size();
    if (currentSize < capacity)
    {
      Record *record = &base_t::operator[](key);
      if (currentSize == size())
	++numCacheHit;
      return record;
    }
    // サイズを増やさないように探す
    Record *result = findInLock(key);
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

template <typename Record>
int osl::container::GeneralSimpleHashTable<Record>::
numCacheHit() const
{
  return table->numCacheHit;
}

template <typename Record>
int osl::container::GeneralSimpleHashTable<Record>::
numRecordAfterFull() const
{
  return table->numRecordAfterFull;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
