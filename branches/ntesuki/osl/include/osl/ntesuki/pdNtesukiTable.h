#ifndef _PD_NTESUKI_TABLE_H
#define _PD_NTESUKI_TABLE_H
#include "osl/ntesuki/pdNtesukiRecord.h"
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
     * A table to hold pdNtesukiRecord.
     */
    class PdNtesukiTable
    {
    private:
      typedef hash_map<SignatureKey, RecordList> ntesuki_hash_map;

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
	 * @return 対応する PdNtesukiRecord へのポインタ.
	 *         (外部から delete 等してはならない)
	 */
	PdNtesukiRecord *allocate(const HashKey& key,
				  const PieceStand& white_stand,
				  signed short distance)
	{
	  if (numEntry < capacity)
	  {
	    RecordList *record_list = &(ntesuki_hash_map::operator[](key.getSignatureKey()));
	    for (RecordList::iterator p = record_list->begin();
		 p != record_list->end(); ++p)
	    {
	      if (p->key.getPieceStand() == key.getPieceStand())//ここに条件を書く
	      {
		++numCacheHit;
		return &(*p);
	      }
	    }

	    ++numEntry;
	    record_list->push_front(PdNtesukiRecord(distance, key,
						    white_stand, record_list));
	    PdNtesukiRecord *result = &(record_list->front());

	    return result;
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
	  ntesuki_hash_map::iterator hit =
	    ntesuki_hash_map::find(key.getSignatureKey());
	  if (hit == ntesuki_hash_map::end())
	  {
	    return 0;
	  }
	  for (RecordList::iterator p = hit->second.begin();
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
      PdNtesukiTable(unsigned int capacity,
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

      /**
       * テーブルをひく. もし要素が見つからなかった場合，
       * テーブルの大きさを増やして良いのなら，
       * 新しい要素を allocate する.
       */
      PdNtesukiRecord *allocate(const HashKey& key,
				const PieceStand& white_stand,
				signed short distance)
      {
	return table->allocate(key, white_stand, distance);
      }

      PdNtesukiRecord *allocateWithMove(const PdNtesukiRecord* record,
					signed short distance,
					NtesukiMove& move)
      {
	if (!move.getRecord())
	{
	  PieceStand white_stand = record->white_stand;
	  const Move m = move.getMove();
	  if (m.player())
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
	  move.setRecord(table->allocate(record->key.newHashWithMove(m),
					 white_stand,
					 distance));
	}
	return move.getRecord();
      }

      PdNtesukiRecord *allocateWithConstMove(const PdNtesukiRecord* record,
					     signed short distance,
					     const NtesukiMove& move)
      {
	PieceStand white_stand = record->white_stand;
	const Move m = move.getMove();
	if (m.player())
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
	return table->allocate(record->key.newHashWithMove(move.getMove()),
			       white_stand,
			       distance);
      }

      /**
       * パスを allocate する. 登録する先は PdNtesukiRecord.
       */
      template <Player P>
      PdNtesukiRecord *allocatePass(PdNtesukiRecord* record,
				    signed short distance)
      {
	assert(record->turn() == P);
	if (record->getPass()) return record->getPass();
	const HashKey key_pass = record->key.newHashWithMove(Move::PASS(P));
	PdNtesukiRecord *after_pass = table->allocate(key_pass,
						      record->white_stand,
						      distance + 1);
	record->setPass(after_pass);
	return after_pass;
      }

      /**
       * テーブルの大きさを変化させずに find する.
       */
      PdNtesukiRecord *find(const HashKey& key)
      {
	return table->find(key);
      }

      const PdNtesukiRecord *find(const HashKey& key) const
      {
	return table->find(key);
      }

      /**
       * 与えられた @param move に格納されている手を返そうとする.
       * なかったらテーブルから引く.
       */
      PdNtesukiRecord *findWithMove(PdNtesukiRecord *record,
				    NtesukiMove& move)
      {
	PdNtesukiRecord* ret = move.getRecord();
	if (ret)  return ret;//もし move に登録されているのならそのまま返す

	/* テーブルを調べ，あったら move に登録しておく
	 */
	ret = table->find(record->key.newHashWithMove(move.getMove()));
	if (ret) move.setRecord(ret);
	return ret;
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
      template <Player attacker>
      bool isConsistent(const PdNtesukiRecord *record, const NumEffectState& state) const;
    };
  } //ntesuki
}// osl

#endif /* _PD_NTESUKI_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
