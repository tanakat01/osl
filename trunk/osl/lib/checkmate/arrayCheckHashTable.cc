#include "osl/checkmate/arrayCheckHashTable.h"
#include <iostream>

osl::checkmate::ArrayCheckHashTable::ArrayCheckHashTable(Player a)
  : buckets(new ElementList[bucketSize]), numElements(0), attacker(a)
{
}
osl::checkmate::ArrayCheckHashTable::~ArrayCheckHashTable()
{
}

void osl::checkmate::ArrayCheckHashTable::clear()
{
  for (unsigned int i=0; i<bucketSize; ++i)
  {
    ElementList& e = buckets[i];
    e.elem.colleagues.clear();
    e.list.clear();
  }
  numElements = 0;
}

void osl::checkmate::ArrayCheckHashTable::confirmNoVisitedRecords() const
{
  int visited = 0;
  for (unsigned int i=0; i<bucketSize; ++i)
  {
    const ElementList& e = buckets[i];
    for (list_t::const_iterator p=e.list.begin(); p!=e.list.end(); ++p)
    {
      const BoardEntry& b = *p;
      visited += b.colleagues.confirmNoVisitedRecords();
      if (visited)
	std::cerr << b.v0 
#ifdef HASH_KEY_128_BIT
		  << " " << b.v3 
#endif
		  << "\n";

    }
  }
  if (visited)
  {
    std::cerr << "ArrayCheckHashTable::confirmNoVisitedRecords " 
	      << visited << " visited nodes found\n";
    abort();
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
