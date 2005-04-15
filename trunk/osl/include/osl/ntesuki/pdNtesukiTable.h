#ifndef _PD_NTESUKI_TABLE_H
#define _PD_NTESUKI_TABLE_H
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/misc/carray.h"
#include "osl/stl/hash_set.h"
#include "osl/pathEncoding.h"
#include "osl/hash/hashKey.h"
#include "osl/stl/hash_map.h"
#include "osl/stl/slist.h"
#include <boost/scoped_ptr.hpp>
#include <stdexcept>

namespace osl
{
  namespace stl
  {
    template <>
    struct hash<Position>{
      unsigned long operator()(const Position& p) const
      {
	return p.uintValue();
      }
    };
  }

  namespace ntesuki
  {
    /**
     * An exception to throw when the table is full.
     */
    struct TableFull : std::runtime_error
    {
      TableFull() : std::runtime_error("table full")
      {
      }
    };
    /**
     * A table to hold pdNtesukiRecord.
     */
    class PdNtesukiTable
    {
      class RecordList : public slist<PdNtesukiRecord>
      {
      };

    private:
      typedef hash_map<HashKey, RecordList> ntesuki_hash_map;

    public:
      class Table : public ntesuki_hash_map
      {
      public:
	unsigned int capacity, numEntry, numCacheHit, numRecordAfterFull;
	Table(unsigned int c) : ntesuki_hash_map(c), capacity(c), numEntry(0), 
				numCacheHit(0), numRecordAfterFull(0)
	{
	}
	~Table()
	{
	}

	/**
	 * @c key と @c last_to に対応する Record を Table から探す.
	 * もし登録されていなかったら新たに登録する.
	 * @param key 局面の Hash値
	 * @param last_to 相手の最後の手の to
	 * @return 対応する PdNtesukiRecord へのポインタ.
	 *         (外部から delete 等してはならない)
	 */
	PdNtesukiRecord *allocate(const HashKey& key, Position last_to,
				  signed short distance)
	{
	  //last_to = Position::STAND();

	  if (numEntry < capacity)
	  {
	    RecordList *record_list = &(ntesuki_hash_map::operator[](key));
	    for (RecordList::iterator p = record_list->begin();
		 p != record_list->end(); ++p)
	    {
	      if (true)//ここに条件を書く
	      {
		++numCacheHit;
		return &(*p);
	      }
	    }

	    ++numEntry;
	    record_list->push_front(PdNtesukiRecord(last_to, distance, key));
	    PdNtesukiRecord *result = &(record_list->front());

	    return result;
	  }

	  // サイズを増やさないように探す
	  PdNtesukiRecord *result = find(key, last_to);

	  if ((result == 0) && (numRecordAfterFull++ == 0) && capacity)
	  {
	    throw TableFull();
	  }
	  return result;
	}

	/**
	 * 表をから局面に対応する RecordList を返す.
	 * 主にデバッグ用. 通常の探索では find や allocate を使うべき.
	 * @param key 局面の HashKey
	 * @return 存在しなければ0
	 *   そうでなければ内部で確保した場所へのポインタ
	 *   (間違っても delete しないこと)
	 */
	RecordList *findState(const HashKey& key)
	{
	  ntesuki_hash_map::iterator hit =
	    ntesuki_hash_map::find(key);
	  if (hit == ntesuki_hash_map::end())
	  {
	    return 0;
	  }
	  return &(hit->second);
	}

	/**
	 * 表を探す．新たに登録する事はない
	 * @return 存在しなければ0
	 *   そうでなければ内部で確保した場所へのポインタ
	 *   (間違っても delete しないこと)
	 */
	PdNtesukiRecord *find(const HashKey& key, Position)
	{
	  ntesuki_hash_map::iterator hit =
	    ntesuki_hash_map::find(key);
	  if (hit == ntesuki_hash_map::end())
	  {
	    return 0;
	  }
	  for (RecordList::iterator p = hit->second.begin();
	       p != hit->second.end(); ++p)
	  {
	    if (true)//ここに条件を書く
	    {
	      ++numCacheHit;
	      return &(*p);
	    }
	  }
	  return 0;
	}

	/**
	 * 取り返しの手がない場合は同じ局面として扱う
	 */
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
      Player attacker;
      /**
       * Loop になったときの PATH をしまっておくための Set
       */
      CArray<PathSet, record_t::SIZE> loopPathSet;

      /**
       * @param capacity 表に保持する最大局面
       */
      explicit PdNtesukiTable(unsigned int capacity,
			      const Player attacker,
			      bool verbose=false);
      ~PdNtesukiTable();

      void clear()
      {
	table->clear();
      }

      Table::const_iterator begin() const
      {
	return table->begin();
      }
      Table::const_iterator end() const
      {
	return table->end();
      }

      PdNtesukiRecord *allocate(const HashKey& key, const Position last_to,
				signed short distance)
      {
	return table->allocate(key, last_to, distance);
      }

      PdNtesukiRecord *find(const HashKey& key, const Position last_to)
      {
	return table->find(key, last_to);
      }

      const PdNtesukiRecord *find(const HashKey& key, const Position last_to) const
      {
	return table->find(key, last_to);
      }

      /**
       * A method to retrive the whole record list for a specific
       * state. Mainly for debug.
       */
      RecordList *findState(const HashKey& key) const
      {
	return table->findState(key);
      }

      unsigned int size() const
      {
	return table->numEntry;//not size()
      }

      unsigned int capacity() const
      {
	return table->capacity;
      }

      bool isVerbose() const;

      void loopSetPath(PathEncoding const& path, int passLeft);
      bool loopFindPath(PathEncoding const& path, int passLeft) const;
      bool isConsistent(const HashKey& key, const NumEffectState& state) const;
    };
  } //ntesuki
}// osl

#endif /* _PD_NTESUKI_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
