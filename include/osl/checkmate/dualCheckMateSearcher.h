/* dualCheckMateSearcher.h
 */
#ifndef _DUALCHECKMATESEARCHER_H
#define _DUALCHECKMATESEARCHER_H

#include "osl/checkmate/checkmateSearcher.h"
#include "osl/checkmate/checkHashTable.h"
#include "osl/checkmate/oraclePool.h"
#include "osl/checkmate/oracleProver.h"

#ifdef CHECKMATE_DEBUG
#  include "osl/checkmate/checkTableAnalyzer.h"
#endif

#include "osl/carray.h"
#include <cassert>

/** ORACLE を最初に試す */
#define USE_ORACLE

namespace osl
{
  namespace checkmate
  {
    inline size_t limitToCheckCount(size_t limit){
      extern CArray<size_t,32> limitToCheckCountTable;
      return limitToCheckCountTable[limit>>7];
    }

    /**
     * 両方の Player の詰みを扱える詰将棋
     */
    template <class State, class Table=CheckHashTable>
    class DualCheckMateSearcher
    {
    public:
      typedef CheckmateSearcher<State, Table> checkmate_t;
      typedef Table table_t;
    private:
      table_t tableBlack, tableWhite;
      checkmate_t checkmateBlack;
      checkmate_t checkmateWhite;
      OraclePool blackOracles, blackOraclesAfterAttack, 
	whiteOracles, whiteOraclesAfterAttack;
      // statistics
      unsigned int proofByOracle, unknownByOracle;
      unsigned int proofBySearch, unknownBySearch, disProofBySearch;
    public:
      explicit DualCheckMateSearcher(size_t totalNodeCount=CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT, bool verboseDestructor=true);
      ~DualCheckMateSearcher();
    
    private:
      template <Player P, class Searcher>
      bool isWinningState(State& state, int nodeLimit, Move& bestMove,
			  Searcher& searcher, 
			  table_t& table, OraclePool& oracles)
      {
#ifdef USE_ORACLE
	const CheckHashRecord *guide = oracles.findOracle(state);
#  ifdef CHECKMATE_DEBUG
	{
	  CheckTableAnalyzer analyzer;
	  analyzer.proofTreeSize(guide, true);
	}
#  endif
	ProofOracleAttack oracle(guide);
	if (oracle.isValid())
	{
	  OracleProver<State,table_t> prover(table);
	  if (prover.template proofWin<P>(state, oracle, bestMove))
	  {
	    ++proofByOracle;
	    assert(bestMove);
	    isValid(bestMove);
	    return true;
	  }
	  ++unknownByOracle;
	}
#endif
	const ProofDisProof proofDisProof
	  = searcher.template hasCheckmateMove<P>(state, nodeLimit, bestMove);
	if (isCheckmateSuccess(proofDisProof))
	{
	  assert(bestMove);
	  isValid(bestMove);
	  ++proofBySearch;
	  const CheckHashRecord *record = table.find(state.getHash());
	  assert(record);
	  oracles.addOracle(state, record);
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
       * @return 相手玉が詰み
       */
      template <Player P>
      bool isWinningState(int nodeLimit, State& state, Move& bestMove)
      {
	assert(state.getTurn() == P);
	if (P == BLACK)
	{
	  return isWinningState<BLACK>
	    (state, nodeLimit, bestMove, 
	     checkmateBlack, tableBlack, blackOracles);
	}
	else
	{
	  return isWinningState<WHITE>
	    (state, nodeLimit, bestMove, 
	     checkmateWhite, tableWhite, whiteOracles);
	}
      }
    private:
      /** @param P 手番 */
      template <Player P>
      bool isLosingState(State& state, int nodeLimit,
			 checkmate_t& searcher, 
			 table_t& table, OraclePool& oracles)
      {
	const Player attacker = PlayerTraits<P>::opponent;
#ifdef USE_ORACLE
	const CheckHashRecord *guide = oracles.findOracle(state);
#  ifdef CHECKMATE_DEBUG
	{
	  CheckTableAnalyzer analyzer;
	  analyzer.proofTreeSize(guide, false);
	}
#  endif
	ProofOracleDefense oracle(guide);
	if (oracle.isValid())
	{
	  OracleProver<State,table_t> prover(table);
	  if (prover.template proofLose<attacker>(state, oracle))
	  {
	    ++proofByOracle;
	    return true;
	  }
	  ++unknownByOracle;
	}
#endif
	const ProofDisProof proofDisProof = searcher.template 
	  hasEscapeMove<attacker>(state, nodeLimit, MOVE_INVALID);
	if (isCheckmateSuccess(proofDisProof))
	{
	  ++proofBySearch;
	  const CheckHashRecord *record = table.find(state.getHash());
	  assert(record);
	  oracles.addOracle(state, record);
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
      bool isLosingState(int nodeLimit, State& state)
      {
	assert(state.getTurn() == P);
	if (P == BLACK)
	{
	  return isLosingState<P>
	    (state, nodeLimit, checkmateWhite, tableWhite, 
	     whiteOraclesAfterAttack);
	}
	else
	{
	  return isLosingState<P>
	    (state, nodeLimit, checkmateBlack, tableBlack, 
	     blackOraclesAfterAttack);
	}
      }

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
    };

  } // namespace checkmate
  using checkmate::DualCheckMateSearcher;
} // namespace osl

#endif /* _DUALCHECKMATESEARCHER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
