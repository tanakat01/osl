/* dualCheckmateSearcher.tcc
 */
#ifndef _DUALCHECKMATESEARCHER_TCC
#define _DUALCHECKMATESEARCHER_TCC

#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/checkmate/checkHistoryToTable.h"
#include <iostream>
#include <iomanip>

template <class Table,class HEstimator,class CostEstimator>
osl::checkmate::DualCheckmateSearcher<Table,HEstimator,CostEstimator>::
CheckmatorWithOracle::
CheckmatorWithOracle(Player attacker, size_t total_nodelimit)
  : table(attacker), 
    searcher(attacker, table, total_nodelimit),
    prover(table), disprover(table),
    shared(new SharedOracles(attacker))
{
}

template <class Table,class HEstimator,class CostEstimator>
osl::checkmate::DualCheckmateSearcher<Table,HEstimator,CostEstimator>::
CheckmatorWithOracle::
CheckmatorWithOracle(const CheckmatorWithOracle& src)
  : table(src.table.getAttacker()), 
    searcher(src.table.getAttacker(), table, src.searcher.totalNodeLimit()),
    prover(table), disprover(table),
    shared(src.shared)
{
}

/* ------------------------------------------------------------------------- */
template <class Table,class HEstimator,class CostEstimator>
osl::checkmate::DualCheckmateSearcher<Table,HEstimator,CostEstimator>::
DualCheckmateSearcher(size_t total_nodelimit)
  : black(BLACK, total_nodelimit), white(WHITE, total_nodelimit), 
    simulation_node_count(0),
    proof_by_oracle(0), unknown_by_oracle(0), disproof_by_oracle(0),
    proof_by_search(0), unknown_by_search(0), disproof_by_search(0)
{
}
template <class Table,class HEstimator,class CostEstimator>
osl::checkmate::DualCheckmateSearcher<Table,HEstimator,CostEstimator>::
~DualCheckmateSearcher()
{
  if (get(BLACK).searcher.verbose() && (oracles(BLACK).oracles.keySize() > 1))
  {
    std::cerr << "oracle p " << std::setw(5) << proof_by_oracle 
	      << " u " << std::setw(5) << unknown_by_oracle
	      << " d " << std::setw(5) << disproof_by_oracle << "\n";
    std::cerr << "search p " << std::setw(5) << proof_by_search
	      << " u " << std::setw(5) << unknown_by_search 
	      << " d " << std::setw(5) << disproof_by_search << "\n";
    std::cerr << "oracles ";
    oracles(BLACK).showStatus();
    std::cerr << " ";
    oracles(WHITE).showStatus();
    std::cerr << "\n";
  }
}

template <class Table,class HEstimator,class CostEstimator>
bool osl::checkmate::DualCheckmateSearcher<Table,HEstimator,CostEstimator>::
isWinningState(int node_limit, NumEffectState& state, 
	       const HashKey& key, const PathEncoding& path,
	       Move& best_move, AttackOracleAges& age, Move last_move)
{
  if (state.getTurn() == BLACK)
    return isWinningState<BLACK>(node_limit, state, key, path, best_move, age, last_move);
  else
    return isWinningState<WHITE>(node_limit, state, key, path, best_move, age, last_move);
}

template <class Table,class HEstimator,class CostEstimator>
bool osl::checkmate::DualCheckmateSearcher<Table,HEstimator,CostEstimator>::
isLosingState(int node_limit, NumEffectState& state, 
	      const HashKey& key, const PathEncoding& path,
	      Move last_move)
{
  if (state.getTurn() == BLACK)
    return isLosingState<BLACK>(node_limit, state, key, path, last_move);
  else
    return isLosingState<WHITE>(node_limit, state, key, path, last_move);
}

template <class Table,class HEstimator,class CostEstimator>
void osl::checkmate::DualCheckmateSearcher<Table,HEstimator,CostEstimator>::
writeRootHistory(const RepetitionCounter& counter, const MoveStack& moves,
		 const SimpleState& state, Player attack)
{
  CheckHistoryToTable::write(getTable(attack), counter, moves,
			     state, attack);
}

template <class Table,class HEstimator,class CostEstimator>
void osl::checkmate::DualCheckmateSearcher<Table,HEstimator,CostEstimator>::
undoWriteRootHistory(const RepetitionCounter& counter,
		     const MoveStack&,
		     const SimpleState&, Player attack)
{
#ifdef CHECKMATE_DEBUG
  CheckHistoryToTable::undoWrite(getTable(attack), counter, attack);
#endif
}

#endif /* _DUALCHECKMATESEARCHER_TCC */
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
