/* simpleHashRecord.cc
 */
#include "osl/search/simpleHashRecord.h"
#include "osl/record/csa.h"
#include <iostream>

void osl::search::
SimpleHashRecord::dump(std::ostream& os) const
{
  os << "SimpleHashRecord " << this << "\n";
  os << "best move " << record::csa::show(best_move.getMove())
	    << " " << best_move.getLogProb()
	    << " " << best_move.record << "\t";
  os << "threatmate " << threatmate << "\n";
  os << "checkmate reead " << checkmate_nodes << "\t"
     << "threatmate reead " << threatmate_nodes << "\n";
  if (hasLowerBound(0))
    os <<  lowerBound();
  else 
    os << "*";
  os << " < ";
  if (hasUpperBound(0))
    os <<  upperBound();
  else 
    os << "*";
  os << "\n";
  moves().dump(os);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
