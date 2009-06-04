/* simpleHashRecord.cc
 */
#include "osl/search/simpleHashRecord.h"
#include "osl/record/csa.h"
#include <map>
#include <iostream>
#include <iomanip>

#ifndef MINIMAL
void osl::search::
SimpleHashRecord::dump(std::ostream& os) const
{
  os << "SimpleHashRecord " << this 
     << " node_count " << nodeCount() << "\n";
  os << "best move " << record::csa::show(best_move.getMove())
	    << " " << best_move.getLogProb()
	    << " " << best_move.record << "\t";
  os << "limit: l " << lower_limit << " u " << upper_limit << "\n";
  os << "in_check " << is_king_in_check << "\n";
  os << "tried oracle " << qrecord.attack_oracle.proof 
     << " " << qrecord.attack_oracle.proof_last_move
     << " " << qrecord.attack_oracle.disproof << "\n";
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
  os << "moves " << limit_of_moves << "\n";
  // moves().dump(os);
  qrecord.dump(os);
}


#endif

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
