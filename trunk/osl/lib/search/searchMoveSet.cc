/* searchMoveSet.cc
 */
#include "osl/search/searchMoveSet.h"

osl::search::
SearchMoveSet::~SearchMoveSet()
{
}

bool osl::search::
SearchMoveSet::isValidAll() const
{
  for (const_iterator p=begin(); p!=end(); ++p)
  {
    if (! p->getMove().isValid())
      return false;
  }
  return true;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
