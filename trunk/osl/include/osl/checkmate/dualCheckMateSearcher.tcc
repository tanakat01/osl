/* dualCheckMateSearcher.tcc
 */
#ifndef _DUALCHECKMATESEARCHER_TCC
#define _DUALCHECKMATESEARCHER_TCC

#include "osl/checkmate/dualCheckMateSearcher.h"
#include <iostream>
#include <iomanip>

template <class State, class Table>
osl::checkmate::DualCheckMateSearcher<State,Table>::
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
template <class State, class Table>
osl::checkmate::DualCheckMateSearcher<State,Table>::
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

template <class State, class Table>
bool osl::checkmate::DualCheckMateSearcher<State,Table>::
isWinningStateSlow(int nodeLimit, State& state, Move& bestMove, int distance)
{
  if (state.getTurn() == BLACK)
    return isWinningState<BLACK>(nodeLimit, state, bestMove, distance);
  else
    return isWinningState<WHITE>(nodeLimit, state, bestMove, distance);
}

template <class State, class Table>
bool osl::checkmate::DualCheckMateSearcher<State,Table>::
isLosingStateSlow(int nodeLimit, State& state, Move lastMove, int distance)
{
  if (state.getTurn() == BLACK)
    return isLosingState<BLACK>(nodeLimit, state, lastMove, distance);
  else
    return isLosingState<WHITE>(nodeLimit, state, lastMove, distance);
}

#endif /* _DUALCHECKMATESEARCHER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
