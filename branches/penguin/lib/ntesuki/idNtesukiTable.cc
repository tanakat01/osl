/* ntesukiTable.cc
 */
#include "osl/ntesuki/idNtesukiTable.h"
#include "osl/ntesuki/idNtesukiRecord.h"
#include "osl/container/generalSimpleHashTable.tcc"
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
