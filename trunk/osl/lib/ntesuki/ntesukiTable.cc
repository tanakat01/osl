#include "osl/trace.h"
OSL_TRACE;

/* ntesukiTable.cc
 */
#include "osl/ntesuki/ntesukiTable.h"
#include "osl/generalSimpleHashTable.tcc"
#include "osl/ntesuki/ntesukiRecord.h"
#include <iostream>

namespace osl
{
  template class GeneralSimpleHashTable <ntesuki::NtesukiRecord>;
}

osl::ntesuki::NtesukiTable::
NtesukiTable(unsigned int capacity, bool verbose)
  : GeneralSimpleHashTable<NtesukiRecord>(capacity), verbose(verbose) {}

osl::ntesuki::NtesukiTable::
~NtesukiTable()
{
  if (verbose)
    {
      std::cerr << "NtesukiTable size: " << size() 
		<< ", cache hit " << table->numCacheHit
		<< ", table full " << table->numRecordAfterFull << "\n";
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
