#include "osl/trace.h"
OSL_TRACE;

/* ntesukiTable.cc
 */
#include "osl/ntesuki/idNtesukiTable.h"
#include "osl/generalSimpleHashTable.tcc"
#include "osl/ntesuki/idNtesukiRecord.h"
#include <iostream>

namespace osl
{
  template class GeneralSimpleHashTable <ntesuki::IdNtesukiRecord>;
}

osl::ntesuki::IdNtesukiTable::
IdNtesukiTable(unsigned int capacity, bool verbose)
  : GeneralSimpleHashTable<IdNtesukiRecord>(capacity), verbose(verbose) {}

osl::ntesuki::IdNtesukiTable::
~IdNtesukiTable()
{
  if (verbose)
    {
      std::cerr << "NtesukiTable size: " << size() 
		<< ", cache hit " << table->numCacheHit
		<< ", table full " << table->numRecordAfterFull << "\n";
    }
}

bool osl::ntesuki::IdNtesukiTable::
isVerbose() const
{
  return verbose;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
