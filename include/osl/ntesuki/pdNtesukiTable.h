#ifndef _PD_NTESUKI_TABLE_H
#define _PD_NTESUKI_TABLE_H
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/misc/carray.h"
#include "osl/stl/hash_set.h"
#include "osl/pathEncoding.h"
#include "osl/hash/hashKey.h"
#include "osl/stl/hash_map.h"
#include <boost/scoped_ptr.hpp>
#include <stdexcept>

namespace osl
{
  namespace ntesuki
  {
    struct TableFull : std::runtime_error
    {
      TableFull() : std::runtime_error("table full")
      {
      }
    };

    class PdNtesukiTable
    {

      class Table : public hash_map<HashKey, PdNtesukiRecord>
      {
      public:
	unsigned int capacity, numCacheHit, numRecordAfterFull;
	Table(unsigned int c) : hash_map<HashKey, PdNtesukiRecord>(c), capacity(c), 
				numCacheHit(0), numRecordAfterFull(0)
	{
	}
	~Table()
	{
	}

	PdNtesukiRecord *allocate(const HashKey& key)
	{
	  const size_t currentSize = size();
	  if (currentSize < capacity)
	  {
	    PdNtesukiRecord *record = &hash_map<HashKey, PdNtesukiRecord>::operator[](key);
	    if (currentSize == size())
	      ++numCacheHit;
	    return record;
	  }
	  // サイズを増やさないように探す
	  PdNtesukiRecord *result = find(key);
	  if ((result == 0) && (numRecordAfterFull++ == 0) && capacity)
	  {
	    throw TableFull();
	  }
	  return result;
	}

	/**
	 * 表を探す．新たに登録する事はない
	 * @return 存在しなければ0
	 *   そうでなければ内部で確保した場所へのポインタ
	 *   (間違っても delete しないこと)
	 */
	PdNtesukiRecord *find(const HashKey& key)
	{
	  hash_map<HashKey, PdNtesukiRecord>::iterator pos = hash_map<HashKey, PdNtesukiRecord>::find(key);
	  if (pos == hash_map<HashKey, PdNtesukiRecord>::end())
	    return 0;

	  ++numCacheHit;
	  return &pos->second;
	}

      };


    private:
      boost::scoped_ptr<Table> table;
      bool verbose;
      
    public:
      typedef PdNtesukiRecord record_t;

      struct HashPathEncoding
      {
	unsigned long operator()(PathEncoding const& pe) const
	{
	  return pe.getPath();
	}
      };
      typedef hash_set<PathEncoding, HashPathEncoding> PathSet;
      /**
       * Loop になったときの PATH をしまっておくための Set
       */
      CArray<PathSet, record_t::SIZE> loopPathSet;

      /**
       * @param capacity 表に保持する最大局面
       */
      explicit PdNtesukiTable(unsigned int capacity=20000000, 
			      bool verbose=false);
      ~PdNtesukiTable();


      void clear()
      {
	table->clear();
      }

      PdNtesukiRecord *allocate(const HashKey& key)
      {
	return table->allocate(key);
      }

      PdNtesukiRecord *find(const HashKey& key)
      {
	return table->find(key);
      }
      
      const PdNtesukiRecord *find(const HashKey& key) const
      {
	return table->find(key);
      }
      
      unsigned int size() const
      {
	return table->size();
      }

      unsigned int capacity() const
      {
	return table->capacity;
      }

      bool isVerbose() const;

      void loopSetPath(PathEncoding const& path, int passLeft);
      bool loopFindPath(PathEncoding const& path, int passLeft) const;
    };
  }
}

#endif /* _PD_NTESUKI_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
