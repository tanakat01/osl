/* dualCheckMateSearcher.h
 */
#ifndef _DUALCHECKMATESEARCHER_H
#define _DUALCHECKMATESEARCHER_H

#include "osl/checkmate/checkmateSearcher.h"
#include "osl/checkmate/checkHashTable.h"
#include "osl/checkmate/oraclePool.h"
#include "osl/checkmate/oracleProver.h"

#ifdef CHECKMATE_DEBUG
#  include "osl/checkmate/analyzer/checkTableAnalyzer.h"
#endif

#include "osl/carray.h"
#include <cassert>
/** ORACLE を最初に試す */
#define USE_ORACLE

namespace osl
{
  namespace checkmate
  {
    inline size_t limitToCheckCount(int limit){
      assert(limit >= 0);
      extern CArray<size_t,32> limitToCheckCountTable;
      return limitToCheckCountTable[limit>>7];
    }

    /**
     * 両方の Player の詰みを扱える詰将棋
     */
    template <class State, class Table=CheckHashTable, class HEstimator=LibertyEstimator, class CostEstimator=PieceCost>
    class DualCheckMateSearcher
    {
    public:
      typedef Table table_t;
      typedef CheckmateSearcher<State, table_t, HEstimator, CostEstimator> checkmate_t;
      typedef OracleProver<State,table_t> prover_t;
    private:
      table_t tableBlack, tableWhite;
      checkmate_t checkmateBlack;
      checkmate_t checkmateWhite;
      prover_t proverBlack, proverWhite;
      OraclePool blackOracles, blackOraclesAfterAttack, 
	whiteOracles, whiteOraclesAfterAttack;
      // statistics
      unsigned int proofByOracle, unknownByOracle;
      unsigned int proofBySearch, unknownBySearch, disProofBySearch;
    public:
      explicit DualCheckMateSearcher(size_t totalNodeCount=CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT, bool verboseDestructor=true);
      ~DualCheckMateSearcher();
    
    private:
      /**
       * @return pair(詰かどうか, oracleが見つかったかどうか)
       */
      template <Player P>
      std::pair<bool,bool>
      isWinningStateByOracle(State& state, const PathEncoding& path,
			     Move& bestMove, 
			     prover_t& prover, OraclePool& oracles)
      {
	const CheckHashRecord *guide = oracles.findOracle(state);
	ProofOracleAttack<P> oracle(guide);
	if (oracle.isValid())
	{
	  if (prover.proofWin(state, path, oracle, bestMove))
	  {
	    ++proofByOracle;
	    assert(bestMove);
	    isValid(bestMove);
	    return std::make_pair(true,true);
	  }
	  ++unknownByOracle;
	  return std::make_pair(false,true);
	}
	return std::make_pair(false,false);
      }
      template <Player P>
      bool isWinningState(State& state, const PathEncoding& path,
			  int nodeLimit, Move& bestMove,
			  checkmate_t& searcher, 
			  prover_t& prover, OraclePool& oracles)
      {
#ifdef USE_ORACLE
	if (isWinningStateByOracle<P>(state, path, bestMove, prover, oracles)
	    .first)
	  return true;
#endif
	const ProofDisProof proofDisProof = searcher.template hasCheckmateMove
	  <P>(state, path, nodeLimit, bestMove);
	if (isCheckmateSuccess(proofDisProof))
	{
	  assert(bestMove);
	  isValid(bestMove);
	  ++proofBySearch;
#ifdef USE_ORACLE
	  const CheckHashRecord *record 
	    = searcher.getTable().find(state.getHash());
	  assert(record);
	  oracles.addOracle(state, record);
#endif
	  return true;
	}
	if (isCheckmateFail(proofDisProof))
	  ++disProofBySearch;
	else
	  ++unknownBySearch;
	return false;
      }
    public:
      /**
       * @return pair(詰かどうか, oracleが見つかったかどうか)
       */
      template <Player P>
      std::pair<bool,bool>
      isWinningStateByOracle(State& state, 
			     const PathEncoding& path, Move& bestMove)
      {
	assert(state.getTurn() == P);
	if (P == BLACK)
	{
	  return isWinningStateByOracle<P>(state, path, bestMove, proverBlack, 
					   blackOracles);
	}
	else
	{
	  return isWinningStateByOracle<P>(state, path, bestMove, proverWhite, 
					   whiteOracles);
	}
      }
      /**
       * @return 相手玉が詰み
       */
      template <Player P>
      bool isWinningState(int nodeLimit, State& state, 
			  const PathEncoding& path, Move& bestMove)
      {
	assert(state.getTurn() == P);
	if (P == BLACK)
	{
	  return isWinningState<BLACK>
	    (state, path, nodeLimit, bestMove, checkmateBlack,
	     proverBlack, blackOracles);
	}
	else
	{
	  return isWinningState<WHITE>
	    (state, path, nodeLimit, bestMove, checkmateWhite, 
	     proverWhite, whiteOracles);
	}
      }
      bool isWinningStateSlow(int nodeLimit, State& state, 
			      const PathEncoding& path, Move& bestMove);
    private:
      /** @param P 手番 */
      template <Player P>
      bool isLosingState(State& state, const PathEncoding& path, 
			 int nodeLimit, Move lastMove, checkmate_t& searcher, 
			 prover_t& prover, OraclePool& oracles)
      {
	const Player attacker = PlayerTraits<P>::opponent;
#ifdef USE_ORACLE
	const CheckHashRecord *guide = oracles.findOracle(state);
	ProofOracleDefense<attacker> oracle(guide);
	if (oracle.isValid())
	{
	  if (prover.proofLose(state, path, oracle, lastMove))
	  {
	    ++proofByOracle;
	    return true;
	  }
	  ++unknownByOracle;
	}
#endif
	const ProofDisProof proofDisProof = searcher.template 
	  hasEscapeMove<attacker>(state, path, nodeLimit, lastMove);
	if (isCheckmateSuccess(proofDisProof))
	{
	  ++proofBySearch;
#ifdef USE_ORACLE
	  const CheckHashRecord *record
	    = searcher.getTable().find(state.getHash());
	  assert(record);
	  oracles.addOracle(state, record);
#endif
	  return true;
	}
	++unknownBySearch;
	return false;
      }
    public:
      /**
       * @return 自玉が詰み
       * 条件: 自玉に王手がかかっていること
       */
      template <Player P>
      bool isLosingState(int nodeLimit, State& state, 
			 const PathEncoding& path, Move lastMove=MOVE_INVALID)
      {
	assert(state.getTurn() == P);
	if (P == BLACK)
	{
	  return isLosingState<P>
	    (state, path, nodeLimit, lastMove, checkmateWhite, proverWhite, 
	     whiteOraclesAfterAttack);
	}
	else
	{
	  return isLosingState<P>
	    (state, path, nodeLimit, lastMove, checkmateBlack, proverBlack, 
	     blackOraclesAfterAttack);
	}
      }
      bool isLosingStateSlow(int nodeLimit, State& state, 
			     const PathEncoding& path, Move lastMove=MOVE_INVALID);

      const checkmate_t& black() const { return checkmateBlack; }
      const checkmate_t& white() const { return checkmateWhite; }

      table_t& getTableBlack()  { return tableBlack; }
      table_t& getTableWhite()  { return tableWhite; }
      const table_t& getTableBlack() const { return tableBlack; }
      const table_t& getTableWhite() const { return tableWhite; }
      const table_t& getTable(Player P) const 
      {
	if (P == BLACK)
	  return tableBlack; 
	else
	  return tableWhite; 
      }
      table_t& getTable(Player P)
      {
	if (P == BLACK)
	  return tableBlack; 
	else
	  return tableWhite; 
      }
    };

  } // namespace checkmate
  using checkmate::DualCheckMateSearcher;
} // namespace osl

#endif /* _DUALCHECKMATESEARCHER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
