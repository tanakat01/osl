/* quiescenceRecord.cc
 */
#include "osl/search/quiescenceRecord.h"
#include <iostream>

void osl::search::
QuiescenceRecord::dump() const
{
  std::cerr << "QuiescenceRecord " << this << "\n";
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
