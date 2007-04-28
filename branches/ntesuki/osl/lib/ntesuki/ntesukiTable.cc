/* ntesukiTable.cc
 */
#include "osl/ntesuki/ntesukiTable.h"
#include "osl/ntesuki/ntesukiTable.tcc"
#include "osl/ntesuki/ntesukiRecord.h"
#include "osl/ntesuki/ntesukiSearcher.h"
#include "osl/state/numEffectState.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/check.h"
#include "osl/effect_util/effectUtil.h"
#include <iostream>
#include <queue>
#include <set>

int osl::ntesuki::NtesukiTable::Table::
largeGCCount = 0;

osl::ntesuki::NtesukiTable::Table::
Table(unsigned int c,
      unsigned int g,
      bool v)
  : ntesuki_hash_map(c), capacity(c), default_gc_size(g),
    verbose(v), no_gc(false), gc_request(false),
    numEntry(0), numCacheHit(0), numRecordAfterFull(0)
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
  int full = 0;
 reallocate:
  if (numEntry < capacity || no_gc)
  {
    if (numEntry >= capacity) gc_request = true;
    NtesukiRecord::RecordList *record_list =
      &(ntesuki_hash_map::operator[](key.getSignatureKey()));
    for (NtesukiRecord::RecordList::iterator p = record_list->begin();
	 p != record_list->end(); ++p)
    {
      if (p->key.getPieceStand() == key.getPieceStand())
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
  
  NtesukiRecord *result = find(key);
  if (result == 0 && full++ == 0 && capacity)
  {
    ++numRecordAfterFull;
    if (default_gc_size > 0)
    {
      collectGarbage(default_gc_size);
      goto reallocate;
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

struct RecordPrinter
{
  osl::state::NumEffectState &state;
  osl::ntesuki::NtesukiTable::Table &table;
  std::vector<osl::ntesuki::NtesukiRecord*> records;
  std::set<HashKey> read_keys;
  int depth, pass_count, pass_depth;

  RecordPrinter(osl::state::NumEffectState &s,
		osl::ntesuki::NtesukiTable::Table &t,
		osl::ntesuki::NtesukiRecord *r)
    : state(s), table(t),
      depth(0), pass_count(0)
  {
    std::cerr << state;
  }

  void enter(osl::ntesuki::NtesukiRecord *r)
  {
    read_keys.insert(r->key);
    records.push_back(r);
    ++depth;
  }
  void exit()
  {
    read_keys.erase(records.back()->key);
    records.pop_back();
    if (pass_depth) pass_count--;
    --depth;
  }
  bool withChildMove(const osl::ntesuki::NtesukiMove& move,
		     osl::ntesuki::NtesukiRecord *child)
  {
    if (move.isPass())
    {
      if (pass_count) return false;
      pass_count++;
      pass_depth = depth;
    }

    for (int i = 0; i < depth - 1; i++)
      std::cerr << "|";
    if (read_keys.find(child->key) != read_keys.end())
    {
      std::cerr << "-" << move.getMove();
      std::cerr << "(loop)\n";
      return false;
    }
    std::cerr << "+" << move.getMove() << "\t"
	      << child->getChildCount() << "\n";
    return true;
  }

  void noChildMove(const osl::ntesuki::NtesukiMove& move)
  {
  }

  bool operator()(const osl::ntesuki::NtesukiMove& lhs,
		  const osl::ntesuki::NtesukiMove& rhs)
  {
    osl::ntesuki::NtesukiRecord *record = records.back();
    ntesuki_assert(record);
    NtesukiRecord *lchild = table.find(record->key.newHashWithMove(lhs.getMove()));
    if (!lchild) return false;
    NtesukiRecord *rchild = table.find(record->key.newHashWithMove(rhs.getMove()));
    if (!rchild) return true;
    return lchild->getChildCount() > rchild->getChildCount();
  }
};

void
osl::ntesuki::NtesukiTable::Table::
collectGarbage(int gc_size)
{
  static int gc_count = 0;
  ++gc_count;
  if (largeGCCount >= 0 && 
      gc_count > largeGCCount)
  {
    if (verbose)
    {
      std::cerr << "\ntoo many GCs, failing\n\n";
      forEachRecordFromRoot<RecordPrinter>();//DEBUG
    }
    throw TableFull();
    return;
  }
  const unsigned int garbage_size = numEntry - gc_size;
  if (verbose)
  {
    std::cerr << "GC: ";
    for (int i = 0; i < 2; i++)
    {
      std::cerr << root->getValue<BLACK>(i) << "\t"
		<< root->getValue<WHITE>(i) << "\t";
    }
    std::cerr << " " << numEntry << " -> ";
  }

  std::priority_queue<NtesukiRecord *,
    std::vector<NtesukiRecord *>,
    CompareChildSize> garbage_list;

  for (iterator it = begin(); it != end(); ++it)
  {
    for (NtesukiRecord::RecordList::iterator p = it->second.begin();
	 p != it->second.end(); ++p)
    {
      NtesukiRecord *record = &(*p);
      if (record->isVisited()
	  //|| record->isFinal()
	  )
      {
	record->addChildCount(garbage_size);
	continue;
      }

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
  
  if (verbose)
  {
    std::cerr << numEntry << "\n";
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
    if (p->key.getPieceStand() == key.getPieceStand())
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
    if (p->key.getPieceStand() == key.getPieceStand())
    {
      hit->second.erase(p);
      --numEntry;
      return;
    }
  }
}

osl::ntesuki::NtesukiTable::
NtesukiTable(unsigned int capacity,
	     unsigned int gc_size,
	     bool verbose)
  : table(new Table(capacity, gc_size, verbose)),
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
