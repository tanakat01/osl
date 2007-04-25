/* ntesukiTable.cc
 */
#include "osl/ntesuki/ntesukiTable.h"
#include "osl/ntesuki/ntesukiRecord.h"
#include "osl/ntesuki/ntesukiSearcher.h"
#include "osl/state/numEffectState.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/check.h"
#include "osl/effect_util/effectUtil.h"
#include <iostream>
#include <queue>

osl::ntesuki::NtesukiTable::Table::
Table(unsigned int c,
      unsigned int g)
  : ntesuki_hash_map(c), capacity(c), numEntry(0), 
    numCacheHit(0), numRecordAfterFull(0),
    gc_size(g)
{
}

osl::ntesuki::NtesukiTable::Table::
~Table()
{
}
  
osl::ntesuki::NtesukiRecord *
osl::ntesuki::NtesukiTable::Table::
allocate(const HashKey& key,
	 const PieceStand& white_stand,
	 signed short distance)
{
 reallocate:
  if (numEntry < capacity)
  {
    numRecordAfterFull = 0;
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
    if (gc_size)
    {
      std::cerr << "4\t" << key << "\n";
      collect_garbage();
      goto reallocate;
    }
    else
    {
      throw TableFull();
    }
  }
  return result;
}

struct CompareChildSize
{
  bool operator()(const osl::ntesuki::NtesukiRecord *lhs,
		  const osl::ntesuki::NtesukiRecord *rhs)
  {
    return lhs->getChildCount() < rhs->getChildCount();
  }
};

void
osl::ntesuki::NtesukiTable::Table::
collect_garbage()
{
  std::priority_queue<NtesukiRecord *,
    std::vector<NtesukiRecord *>,
    CompareChildSize> garbage_list;

  const unsigned int garbage_size = capacity - gc_size;
  for (iterator it = begin(); it != end(); ++it)
  {
    for (NtesukiRecord::RecordList::iterator p = it->second.begin();
	 p != it->second.end(); ++p)
    {
      NtesukiRecord *record = &(*p);

      garbage_list.push(record);

      if (garbage_list.size() > garbage_size)
      {
	garbage_list.pop();
      }
    }
  }

  while (!garbage_list.empty())
  {
    NtesukiRecord *garbage = garbage_list.top();
    erase(garbage->key);
    garbage_list.pop();
  }
}

osl::ntesuki::NtesukiRecord *
osl::ntesuki::NtesukiTable::Table::
find(const HashKey& key)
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

void
osl::ntesuki::NtesukiTable::Table::
erase(const HashKey& key)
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

osl::ntesuki::NtesukiTable::
NtesukiTable(unsigned int capacity,
	     bool verbose,
	     unsigned gc_size)
  : table(new Table(capacity, gc_size)),
    verbose(verbose),
    depths(200,0)
 {}

osl::ntesuki::NtesukiTable::
~NtesukiTable()
{
  if (verbose)
  {
    std::cerr << "~NtesukiTable size " << size()
	      << ", cache hit " << table->numCacheHit
	      << ", table full " << table->numRecordAfterFull << "\n";

    ntesuki_hash_map::const_iterator hit = this->begin();
    while (hit != this->end())
    {
      const NtesukiRecord::RecordList& record_list = hit->second;
      for (NtesukiRecord::RecordList::const_iterator p = record_list.begin();
	   p != record_list.end(); ++p)
      {
	const NtesukiRecord& r = *p;
	const unsigned short d = r.distance;
	if (d >= 200)
	{
	  std::cerr << d << r << "\n";
	  abort();
	}
	depths[d]++;
      }
      hit++;
    }

    for (int depth = 0; depth < 200; depth++)
    {
      if (depths[depth] != 0)
      {
	std::cerr << "depth: " << depth << " " << depths[depth] << "\n";
      }
    }
  }
}

bool osl::ntesuki::NtesukiTable::
isVerbose() const
{
  return verbose;
}
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
