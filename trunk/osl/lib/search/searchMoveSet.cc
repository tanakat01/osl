/* searchMoveSet.cc
 */
#include "osl/search/searchMoveSet.h"
#include "osl/search/simpleHashRecord.h"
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
    std::cerr << " " << p->getLogProb();
    
#ifndef NDEBUG
    std::cerr << "\t" << p->record << " " << &*p;
#endif
    if (p->record)
    {
      std::cerr << "\t";
      if (p->record->hasLowerBound(0))
	std::cerr <<  p->record->lowerBound();
      else 
	std::cerr << "*";
      std::cerr << " < ";
      if (p->record->hasUpperBound(0))
	std::cerr <<  p->record->upperBound();
      else 
	std::cerr << "*";
    }
    std::cerr << "\n";
    assert(p->getMove().isValid());
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
