#include "osl/trace.h"
OSL_TRACE;

/* sameBoardList.cc
 */
#include "osl/checkmate/sameBoardList.h"
#include <iostream>
osl::checkmate::
SameBoardList::~SameBoardList()
{
}

void osl::checkmate::
SameBoardList::clear() 
{
  colleagues.clear();
}

size_t osl::checkmate::
SameBoardList::confirmNoVisitedRecords() const
{
  size_t visited = 0;
  for (list_t::const_iterator q=colleagues.begin(); q!=colleagues.end(); ++q)
  {
    if (q->isVisited)
    {
      ++visited;
      std::cerr << q->blackStand() << " " << &*q << "\n";
    }
  }
  return visited;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
