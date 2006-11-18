/* ntesukiTable.cc
 */
#include "osl/ntesuki/ntesukiTable.h"
#include "osl/ntesuki/ntesukiRecord.h"
#include "osl/ntesuki/ntesukiSearcher.h"
#include "osl/state/numEffectState.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/check.h"
#include "osl/ntesuki/enhancements.h"
#include "osl/effect_util/effectUtil.h"
#include <iostream>

osl::ntesuki::NtesukiTable::
NtesukiTable(unsigned int capacity, bool verbose)
  : table(new Table(capacity)), verbose(verbose),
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
