/* dualCheckMateSearcher.h
 */
#ifndef _DUALCHECKMATESEARCHER_H
#define _DUALCHECKMATESEARCHER_H

#include "osl/checkmate/checkmateSearcher.h"
#include "osl/checkmate/checkHashTable.h"
#include "osl/checkmate/oraclePool.h"
#include "osl/checkmate/oraclePoolLastMove.h"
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
      struct CheckmatorWithOracle
      {
	table_t table;
	checkmate_t searcher;
	prover_t prover;
	OraclePool oracles;
	OraclePoolLastMove oracles_last_move;
	OraclePool oracles_after_attack;
	CheckmatorWithOracle(Player attacker, 
			     size_t totalNodeCount, bool verboseDestructor)
	  : table(attacker), 
	    searcher(attacker, table, totalNodeCount, verboseDestructor),
	    prover(table), oracles(attacker), oracles_last_move(attacker),
	    oracles_after_attack(attacker)
	{
	}
      };
    private:
      CheckmatorWithOracle black, white;
      CheckmatorWithOracle& get(Player attacker)
      {
	return (attacker == BLACK) ? black : white;
      }
      const CheckmatorWithOracle& get(Player attacker) const
      {
	return (attacker == BLACK) ? black : white;
      }
      // statistics
      unsigned int proofByOracle, unknownByOracle;
      unsigned int proofBySearch, unknownBySearch, disProofBySearch;
    public:
      explicit DualCheckMateSearcher(size_t totalNodeCount=CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT, 
				     bool verboseDestructor=true);
      ~DualCheckMateSearcher();

    private:
      template <Player P>
      bool isWinningStateByOracle(State& state, const PathEncoding& path,
				  Move& best_move, ProofOracleAttack<P> oracle)
      {
	if (oracle.isValid())
	{
	  if (get(P).prover.proofWin(state, path, oracle, best_move))
	  {
	    ++proofByOracle;
	    assert(best_move);
	    assert(isValid(best_move));
	    return true;
	  }
	  ++unknownByOracle;
	  return false;
	}
	return false;
      }
    public:
      /**
       * @return 詰かどうか
       */
      template <Player P>
      bool isWinningStateByOracle(State& state, const PathEncoding& path,
				  Move& best_move)
      {
	assert(state.getTurn() == P);
	const CheckHashRecord *guide = get(P).oracles.findOracle(state);
	ProofOracleAttack<P> oracle(guide);
	return isWinningStateByOracle(state, path, best_move, oracle);
      }
      /**
       * @return 詰かどうか
       */
      template <Player P>
      bool isWinningStateByOracleLastMove(State& state, const PathEncoding& path,
					  Move& best_move, Move last_move)
      {
	assert(state.getTurn() == P);
	if (isOffBoard(getFrom(last_move)))
	  return false;

	const Position king_position = state.getKingPosition(alt(P));
	const CheckHashRecord *guide 
	  = get(P).oracles_last_move.findOracle(king_position, last_move);
	ProofOracleAttack<P> oracle(guide);
	return isWinningStateByOracle(state, path, best_move, oracle);
      }
      bool isWinningStateByOracleLastMove(State& state, const PathEncoding& path,
					  Move& best_move, Move last_move)
      {
	if (state.getTurn() == BLACK)
	  return isWinningStateByOracleLastMove<BLACK>(state, path, best_move, last_move);
	return isWinningStateByOracleLastMove<WHITE>(state, path, best_move, last_move);
      }
      /**
       * @return 相手玉が詰み
       */
      template <Player P>
      bool isWinningState(int node_limit, State& state, const PathEncoding& path,
			  Move& best_move, Move last_move=MOVE_INVALID)
      {
	assert(state.getTurn() == P);
	assert(path.getTurn() == P);
#ifdef USE_ORACLE
	if (isWinningStateByOracleLastMove<P>(state, path, best_move, last_move))
	  return true;
	if (isWinningStateByOracle<P>(state, path, best_move))
	  return true;
#endif
	const ProofDisProof proof_disproof 
	  = get(P).searcher.template hasCheckmateMove<P>(state, path, node_limit, best_move);
	if (isCheckmateSuccess(proof_disproof))
	{
	  assert(best_move);
	  assert(isValid(best_move));
	  ++proofBySearch;
#ifdef USE_ORACLE
	  const CheckHashRecord *record 
	    = get(P).searcher.getTable().find(state.getHash());
	  assert(record);
	  get(P).oracles.addOracle(state, record);
	  if (! isOffBoard(getFrom(last_move)))
	  {
	    const Position king_position = state.getKingPosition(alt(P));
	    get(P).oracles_last_move.addOracle(king_position, last_move, record);
	  }
#endif
	  return true;
	}
	if (isCheckmateFail(proof_disproof))
	  ++disProofBySearch;
	else
	  ++unknownBySearch;
	return false;
      }
      bool isWinningStateSlow(int node_limit, State& state, const PathEncoding& path,
			      Move& best_move, Move last_move=MOVE_INVALID);
      /**
       * @return 自玉が詰み
       * 条件: 自玉に王手がかかっていること
       * @param P 手番 
       */
      template <Player P>
      bool isLosingState(int node_limit, State& state, const PathEncoding& path, 
			 Move last_move=MOVE_INVALID)
      {
	assert(state.getTurn() == P);
	assert(path.getTurn() == P);
	const Player attacker = PlayerTraits<P>::opponent;
	OraclePool& oracles = get(attacker).oracles_after_attack;
#ifdef USE_ORACLE
	const CheckHashRecord *guide = oracles.findOracle(state);
	ProofOracleDefense<attacker> oracle(guide);
	if (oracle.isValid())
	{
	  if (get(attacker).prover.proofLose(state, path, oracle, last_move))
	  {
	    ++proofByOracle;
	    return true;
	  }
	  ++unknownByOracle;
	}
#endif
	const ProofDisProof proof_disproof = get(attacker).searcher.template 
	  hasEscapeMove<attacker>(state, path, node_limit, last_move);
	if (isCheckmateSuccess(proof_disproof))
	{
	  ++proofBySearch;
#ifdef USE_ORACLE
	  const CheckHashRecord *record
	    = get(attacker).searcher.getTable().find(state.getHash());
	  assert(record);
	  oracles.addOracle(state, record);
#endif
	  return true;
	}
	++unknownBySearch;
	return false;
      }
      bool isLosingStateSlow(int node_limit, State& state, 
			     const PathEncoding& path, Move last_move=MOVE_INVALID);

      const checkmate_t& searcher(Player P) const { return get(P).searcher; }
      const table_t& getTable(Player P) const { return get(P).table; }
      table_t& getTable(Player P)  { return get(P).table; }
    };

  } // namespace checkmate
  using checkmate::DualCheckMateSearcher;
} // namespace osl

#endif /* _DUALCHECKMATESEARCHER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
