/* dualCheckmateSearcher.tcc
 */
#ifndef _DUALCHECKMATESEARCHER_TCC
#define _DUALCHECKMATESEARCHER_TCC

#include "osl/checkmate/dualCheckmateSearcher.h"
#include <iostream>
#include <iomanip>

template <class State,class Table,class HEstimator,class CostEstimator>
osl::checkmate::DualCheckmateSearcher<State,Table,HEstimator,CostEstimator>::
CheckmatorWithOracle::
CheckmatorWithOracle(Player attacker, 
		     size_t total_nodecount, bool verbose_destructor)
  : table(attacker), 
    searcher(attacker, table, total_nodecount, verbose_destructor),
    prover(table), disprover(table), oracles(attacker), oracles_last_move(attacker),
    oracles_after_attack(attacker)
{
}

template <class State,class Table,class HEstimator,class CostEstimator>
void osl::checkmate::DualCheckmateSearcher<State,Table,HEstimator,CostEstimator>::
CheckmatorWithOracle::showOracleStatus() const
{
  std::cerr << oracles.keySize() << ":"
	    << oracles.totalSize() << " "
	    << oracles_after_attack.keySize() << ":"
	    << oracles_after_attack.totalSize();
}

/* ------------------------------------------------------------------------- */
template <class State,class Table,class HEstimator,class CostEstimator>
osl::checkmate::DualCheckmateSearcher<State,Table,HEstimator,CostEstimator>::
DualCheckmateSearcher(size_t total_nodecount, bool verbose_destructor)
  : black(BLACK, total_nodecount, verbose_destructor), 
    white(WHITE, total_nodecount, verbose_destructor),
    proofByOracle(0), unknownByOracle(0), disproofByOracle(0),
    proofBySearch(0), unknownBySearch(0), disproofBySearch(0)
{
}
template <class State,class Table,class HEstimator,class CostEstimator>
osl::checkmate::DualCheckmateSearcher<State,Table,HEstimator,CostEstimator>::
~DualCheckmateSearcher()
{
  if (get(BLACK).searcher.verbose() && (get(BLACK).oracles.keySize() > 1))
  {
    std::cerr << "oracle p " << std::setw(5) << proofByOracle 
	      << " u " << std::setw(5) << unknownByOracle
	      << " d " << std::setw(5) << disproofByOracle << "\n";
    std::cerr << "search p " << std::setw(5) << proofBySearch
	      << " u " << std::setw(5) << unknownBySearch 
	      << " d " << std::setw(5) << disproofBySearch << "\n";
    std::cerr << "oracles ";
    get(BLACK).showOracleStatus();
    std::cerr << " ";
    get(WHITE).showOracleStatus();
    std::cerr << "\n";
  }
}

template <class State,class Table,class HEstimator,class CostEstimator>
bool osl::checkmate::DualCheckmateSearcher<State,Table,HEstimator,CostEstimator>::
isWinningStateSlow(int nodeLimit, State& state, const PathEncoding& path,
		   Move& bestMove, unsigned short& age, Move last_move)
{
  if (state.getTurn() == BLACK)
    return isWinningState<BLACK>(nodeLimit, state, path, bestMove, age, last_move);
  else
    return isWinningState<WHITE>(nodeLimit, state, path, bestMove, age, last_move);
}

template <class State,class Table,class HEstimator,class CostEstimator>
bool osl::checkmate::DualCheckmateSearcher<State,Table,HEstimator,CostEstimator>::
isLosingStateSlow(int nodeLimit, State& state, const PathEncoding& path,
		  unsigned short& age, Move last_move)
{
  if (state.getTurn() == BLACK)
    return isLosingState<BLACK>(nodeLimit, state, path, age, last_move);
  else
    return isLosingState<WHITE>(nodeLimit, state, path, age, last_move);
}

#endif /* _DUALCHECKMATESEARCHER_TCC */
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
