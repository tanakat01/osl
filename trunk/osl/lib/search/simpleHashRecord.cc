/* simpleHashRecord.cc
 */
#include "osl/search/simpleHashRecord.h"
#include "osl/record/csa.h"
#include <iostream>

void osl::search::
SimpleHashRecord::dump(std::ostream& os) const
{
  os << "SimpleHashRecord " << this << "\n";
  std::cerr << "best move " << record::csa::show(best_move.getMove())
	    << " " << best_move.getLogProb()
	    << " " << best_move.record << "\t";
  if (hasLowerBound(0))
    std::cerr <<  lowerBound();
  else 
    std::cerr << "*";
  std::cerr << " < ";
  if (hasUpperBound(0))
    std::cerr <<  upperBound();
  else 
    std::cerr << "*";
  std::cerr << "\n";
  moves().dump();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
