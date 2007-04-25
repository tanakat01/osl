#ifndef _PD_NTESUKI_TABLE_H
#define _PD_NTESUKI_TABLE_H
#include "osl/ntesuki/ntesukiRecord.h"
#include "osl/ntesuki/ntesukiMove.h"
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
     * A table to hold ntesukiRecord.
     */
    class NtesukiTable
    {
    private:
      typedef hash_map<SignatureKey, NtesukiRecord::RecordList> ntesuki_hash_map;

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
	 * @c key に対応する Record を Table から探す.
	 * もし登録されていなかったら新たに登録する.
	 * @param key 局面の Hash値
	 * @return 対応する NtesukiRecord へのポインタ.
	 *         (外部から delete 等してはならない)
	 */
	NtesukiRecord *allocate(const HashKey& key,
				  const PieceStand& white_stand,
				  signed short distance)
	{
	  if (numEntry < capacity)
	  {
	    NtesukiRecord::RecordList *record_list =
	      &(ntesuki_hash_map::operator[](key.getSignatureKey()));
	    for (NtesukiRecord::RecordList::iterator p = record_list->begin();
		 p != record_list->end(); ++p)
	    {
	      if (p->key.getPieceStand() == key.getPieceStand())//ここに条件を書く
	      {
		++numCacheHit;
		return &(*p);
	      }
	    }

	    ++numEntry;
	    const NtesukiRecord r(distance, key, white_stand, record_list);
	    record_list->push_front(r);
	    NtesukiRecord *result = &(record_list->front());

	    return result;
	  }

	  // サイズを増やさないように探す
	  NtesukiRecord *result = find(key);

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
	NtesukiRecord *find(const HashKey& key)
	{
	  ntesuki_hash_map::iterator hit =
	    ntesuki_hash_map::find(key.getSignatureKey());
	  if (hit == ntesuki_hash_map::end())
	  {
	    return 0;
	  }
	  for (NtesukiRecord::RecordList::iterator p = hit->second.begin();
	       p != hit->second.end(); ++p)
	  {
	    if (p->key.getPieceStand() == key.getPieceStand())//ここに条件を書く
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

	/**
	 * 表に登録された要素を削除する.
	 */
	void erase(const HashKey& key)
	{
	  ntesuki_hash_map::iterator hit =
	    ntesuki_hash_map::find(key.getSignatureKey());
	  if (hit == ntesuki_hash_map::end())
	  {
	    return;
	  }
	  for (NtesukiRecord::RecordList::iterator p = hit->second.begin();
	       p != hit->second.end(); ++p)
	  {
	    if (p->key.getPieceStand() == key.getPieceStand())//ここに条件を書く
	    {
	      hit->second.erase(p);
	      --numEntry;
	      return;
	    }
	  }
	}
      };


    private:
      boost::scoped_ptr<Table> table;
      bool verbose;

    public:
      typedef NtesukiRecord record_t;

      struct HashPathEncoding
      {
	unsigned long operator()(PathEncoding const& pe) const
	{
	  return pe.getPath();
	}
      };
      typedef hash_set<PathEncoding, HashPathEncoding> PathSet;

      std::vector<int> depths;

      /**
       * @param capacity 表に保持する最大局面
       */
      NtesukiTable(unsigned int capacity,
		     bool verbose=false);
      ~NtesukiTable();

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

      /**
       * テーブルをひく. もし要素が見つからなかった場合，
       * テーブルの大きさを増やして良いのなら，
       * 新しい要素を allocate する.
       */
      NtesukiRecord *allocate(const HashKey& key,
			      const PieceStand& white_stand,
			      signed short distance)
      {
	return table->allocate(key, white_stand, distance);
      }

      NtesukiRecord *allocateWithMove(const NtesukiRecord* record,
				      signed short distance,
				      const NtesukiMove& move)
      {
	PieceStand white_stand = record->white_stand;
	const Move m = move.getMove();
	if (!move.isPass() && m.player())
	{
	  if (m.isDrop())
	  {
	    white_stand.sub(m.ptype());
	  }
	  else if (m.capturePtype() != PTYPE_EMPTY)
	  {
	    white_stand.add(unpromote(m.capturePtype()));
	  }
	}
	return table->allocate(record->key.newHashWithMove(m),
			       white_stand, distance);
      }

      /**
       * テーブルの大きさを変化させずに find する.
       */
      NtesukiRecord *find(const HashKey& key)
      {
	return table->find(key);
      }

      const NtesukiRecord *find(const HashKey& key) const
      {
	return table->find(key);
      }

      /**
       * 表に登録された要素を削除する.
       */
      void erase(const HashKey& key)
      {
	table->erase(key);
      }

      /**
       * 与えられた @param move に格納されている手を返そうとする.
       * なかったらテーブルから引く.
       */
      NtesukiRecord *findWithMove(const NtesukiRecord *record,
				  const NtesukiMove& move)
      {
	/* テーブルを調べ，あったら move に登録しておく
	 */
	//関係ないところから持ってきた move だと record にない piece を drop する可能性が
	if (move.isNormal() && move.isDrop())
	{
	  const Ptype drop_type = unpromote(move.getMove().ptype());
	  const PieceStand ps = record->getPieceStandSlow(move.getMove().player());
	  if (ps.get(drop_type) == 0)
	  {
	    return NULL;
	  }
	}
	return table->find(record->key.newHashWithMove(move.getMove()));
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
    };
  } //ntesuki
}// osl

#endif /* _PD_NTESUKI_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
