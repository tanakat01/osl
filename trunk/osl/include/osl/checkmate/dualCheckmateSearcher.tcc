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
CheckmatorWithOracle(Player attacker, size_t total_nodecount)
  : table(attacker), 
    searcher(attacker, table, total_nodecount),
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
DualCheckmateSearcher(size_t total_nodecount)
  : black(BLACK, total_nodecount), 
    white(WHITE, total_nodecount),
    proof_by_oracle(0), unknown_by_oracle(0), disproof_by_oracle(0),
    proof_by_search(0), unknown_by_search(0), disproof_by_search(0)
{
}
template <class State,class Table,class HEstimator,class CostEstimator>
osl::checkmate::DualCheckmateSearcher<State,Table,HEstimator,CostEstimator>::
~DualCheckmateSearcher()
{
  if (get(BLACK).searcher.verbose() && (get(BLACK).oracles.keySize() > 1))
  {
    std::cerr << "oracle p " << std::setw(5) << proof_by_oracle 
	      << " u " << std::setw(5) << unknown_by_oracle
	      << " d " << std::setw(5) << disproof_by_oracle << "\n";
    std::cerr << "search p " << std::setw(5) << proof_by_search
	      << " u " << std::setw(5) << unknown_by_search 
	      << " d " << std::setw(5) << disproof_by_search << "\n";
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
