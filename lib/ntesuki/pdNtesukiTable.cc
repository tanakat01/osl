/* ntesukiTable.cc
 */
#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/generalSimpleHashTable.tcc"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include <iostream>

namespace osl
{
  template class GeneralSimpleHashTable <ntesuki::PdNtesukiRecord>;
}

osl::ntesuki::PdNtesukiTable::
PdNtesukiTable(unsigned int capacity, bool verbose)
  : GeneralSimpleHashTable<PdNtesukiRecord>(capacity), verbose(verbose) {}

osl::ntesuki::PdNtesukiTable::
~PdNtesukiTable()
{
  if (verbose)
    {
      std::cerr << "NtesukiTable size: " << size() 
		<< ", cache hit " << table->numCacheHit
		<< ", table full " << table->numRecordAfterFull << "\n";
    }
}

bool osl::ntesuki::PdNtesukiTable::
isVerbose() const
{
  return verbose;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
