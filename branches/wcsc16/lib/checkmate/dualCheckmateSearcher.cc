/* dualCheckmateSearcher.cc
 */
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/checkmate/dualCheckmateSearcher.tcc"
#include "osl/checkmate/dominanceTable.h"
#include "osl/state/hashEffectState.h"

namespace osl
{
  namespace checkmate
  {
    // explicit template instantiation
    template class DualCheckmateSearcher<DominanceTable,LibertyEstimator,PieceCost>;
  }
}

osl::checkmate::
SharedOracles::SharedOracles(Player attacker)
  : oracles(attacker), oracles_last_move(attacker),
    oracles_after_attack(attacker)
{
}

void osl::checkmate::
SharedOracles::showStatus() const
{
  std::cerr << oracles.keySize() << ":"
	    << oracles.totalSize() << " "
	    << oracles_after_attack.keySize() << ":"
	    << oracles_after_attack.totalSize();
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
