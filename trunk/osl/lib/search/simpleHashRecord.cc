/* simpleHashRecord.cc
 */
#include "osl/search/simpleHashRecord.h"
#include <iostream>

void osl::search::
SimpleHashRecord::dump() const
{
  std::cerr << "SimpleHashRecord " << this << "\n";
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
