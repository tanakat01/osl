/* searchMoveSet.cc
 */
#include "osl/search/searchMoveSet.h"
#include "osl/record/csa.h"
#include <iostream>

osl::search::
SearchMoveSet::~SearchMoveSet()
{
  assert(isValidAll());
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

void osl::search::
SearchMoveSet::dump() const
{
  size_t i=0;
  for (const_iterator p=begin(); p!=end(); ++p, ++i)
  {
    std::cerr << 'M' << i << "\t" << record::csa::show(p->getMove());
    std::cerr << " " << p->getLogProb() 
#ifndef NDEBUG
	      << "\t" << p->record << " " << &*p
#endif
	      << "\n";
    assert(p->getMove().isValid());
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
