/* dualCheckMateSearcher.tcc
 */
#ifndef _DUALCHECKMATESEARCHER_TCC
#define _DUALCHECKMATESEARCHER_TCC

#include "osl/checkmate/dualCheckMateSearcher.h"
#include <iostream>
#include <iomanip>

template <class State,class Table,class HEstimator,class CostEstimator>
osl::checkmate::DualCheckMateSearcher<State,Table,HEstimator,CostEstimator>::
DualCheckMateSearcher(size_t totalNodeCount, bool verboseDestructor)
  : tableBlack(BLACK), tableWhite(WHITE),
    checkmateBlack(BLACK, tableBlack,totalNodeCount,verboseDestructor), 
    checkmateWhite(WHITE, tableWhite,totalNodeCount,verboseDestructor),
    proverBlack(tableBlack), proverWhite(tableWhite),
    blackOracles(BLACK), blackOraclesAfterAttack(BLACK),
    whiteOracles(WHITE), whiteOraclesAfterAttack(WHITE),
    proofByOracle(0), unknownByOracle(0),
    proofBySearch(0), unknownBySearch(0), disProofBySearch(0)
{
}
template <class State,class Table,class HEstimator,class CostEstimator>
osl::checkmate::DualCheckMateSearcher<State,Table,HEstimator,CostEstimator>::
~DualCheckMateSearcher()
{
  if (checkmateBlack.verbose() && (blackOracles.size() > 1))
  {
    std::cerr << "oracle p " << std::setw(5) << proofByOracle 
	      << " u " << std::setw(5) << unknownByOracle << "\n";
    std::cerr << "search p " << std::setw(5) << proofBySearch
	      << " u " << std::setw(5) << unknownBySearch 
	      << " d " << std::setw(5) << disProofBySearch << "\n";
    std::cerr << "oracles " << blackOracles.size() << " "
	      << blackOraclesAfterAttack.size() << " "
	      << whiteOracles.size() << " "
	      << whiteOraclesAfterAttack.size() << "\n";
  }
}

template <class State,class Table,class HEstimator,class CostEstimator>
bool osl::checkmate::DualCheckMateSearcher<State,Table,HEstimator,CostEstimator>::
isWinningStateSlow(int nodeLimit, State& state, const PathEncoding& path,
		   Move& bestMove)
{
  if (state.getTurn() == BLACK)
    return isWinningState<BLACK>(nodeLimit, state, path, bestMove);
  else
    return isWinningState<WHITE>(nodeLimit, state, path, bestMove);
}

template <class State,class Table,class HEstimator,class CostEstimator>
bool osl::checkmate::DualCheckMateSearcher<State,Table,HEstimator,CostEstimator>::
isLosingStateSlow(int nodeLimit, State& state, const PathEncoding& path,
		  Move lastMove)
{
  if (state.getTurn() == BLACK)
    return isLosingState<BLACK>(nodeLimit, state, path, lastMove);
  else
    return isLosingState<WHITE>(nodeLimit, state, path, lastMove);
}

#endif /* _DUALCHECKMATESEARCHER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
