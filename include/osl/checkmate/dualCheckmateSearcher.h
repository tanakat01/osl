/* dualCheckmateSearcher.h
 */
#ifndef _DUALCHECKMATESEARCHER_H
#define _DUALCHECKMATESEARCHER_H

#include "osl/checkmate/checkmateSearcher.h"
#include "osl/checkmate/checkHashTable.h"
#include "osl/checkmate/oraclePool.h"
#include "osl/checkmate/oraclePoolLastMove.h"
#include "osl/checkmate/oracleProver.h"
#include "osl/checkmate/oracleDisprover.h"

#ifdef CHECKMATE_DEBUG
#  include "osl/checkmate/analyzer/checkTableAnalyzer.h"
#endif

#include "osl/misc/carray.h"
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
    class DualCheckmateSearcher
    {
    public:
      typedef Table table_t;
      typedef CheckmateSearcher<State, table_t, HEstimator, CostEstimator> checkmate_t;
      typedef OracleProver<State,table_t> prover_t;
      typedef OracleDisprover<State,table_t> disprover_t;
      struct CheckmatorWithOracle
      {
	table_t table;
	checkmate_t searcher;
	prover_t prover;
	disprover_t disprover;
	OraclePool oracles;
	OraclePoolLastMove oracles_last_move;
	OraclePool oracles_after_attack;
	CheckmatorWithOracle(Player attacker, size_t total_nodecount);
	void showOracleStatus() const;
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
      static const int disproof_oracle_record_limit = 500;
      // statistics
      unsigned int proof_by_oracle, unknown_by_oracle, disproof_by_oracle;
      unsigned int proof_by_search, unknown_by_search, disproof_by_search;
    public:
      /**
       * @param total_node_count このinstance経由で読む最大のノード数.
       * isWinningState などで適切な node_limit を与えていれば通常は
       * 非常に大きな値で良い.
       */
      explicit DualCheckmateSearcher(size_t total_node_count=CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT);
      ~DualCheckmateSearcher();
      void setVerbose(bool verbose=true) { 
	get(BLACK).searcher.setVerbose(verbose);
	get(WHITE).searcher.setVerbose(verbose);
      }
    private:
      template <Player P>
      bool isWinningStateByOracle(State& state, const PathEncoding& path,
				  Move& best_move, ProofOracleAttack<P> oracle)
      {
	if (oracle.isValid())
	{
	  if (get(P).prover.proofWin(state, path, oracle, best_move))
	  {
	    ++proof_by_oracle;
	    assert(best_move.isValid());
	    return true;
	  }
	  ++unknown_by_oracle;
	  return false;
	}
	return false;
      }
      template <Player P>
      bool isNotWinningStateByOracle(State& state, const PathEncoding& path,
				     DisproofOracleAttack<P> oracle)
      {
	if (oracle.isValid())
	{
	  if (get(P).disprover.proofNoCheckmate(state, path, oracle))
	  {
	    ++disproof_by_oracle;
	    return true;
	  }
	  ++unknown_by_oracle;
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
				  Move& best_move, unsigned short& oracle_age)
      {
	assert(state.getTurn() == P);
	const PieceStand black_stand = state.getHash().blackStand();
	while (true)
	{
#ifndef NDEBUG
	  const unsigned int old_age = oracle_age;
#endif
	  const CheckHashRecord *guide 
	    = get(P).oracles.findProofOracle(state, black_stand, oracle_age);
	  if (! guide)
	    break;
	  assert(old_age < oracle_age);
	  ProofOracleAttack<P> oracle(guide);
	  if (isWinningStateByOracle(state, path, best_move, oracle))
	    return true;
	  if (oracle_age == 1)
	    break;
	}
	return false;
      }
      /**
       * @param oracle_age 同じoracleを2度試さないための栞
       * @return 不詰かどうか
       */
      template <Player P>
      bool isNotWinningStateByOracle(State& state, const PathEncoding& path,
				     unsigned short& oracle_age)
      {
	assert(state.getTurn() == P);
	const PieceStand black_stand = state.getHash().blackStand();
	const CheckHashRecord *guide 
	  = get(P).oracles.findDisproofOracle(state, black_stand, oracle_age);
	DisproofOracleAttack<P> oracle(guide);
	return isNotWinningStateByOracle(state, path, oracle);
      }
      /**
       * @param oracle_age 同じoracleを2度試さないための栞
       * @return 詰かどうか
       */
      template <Player P>
      bool isWinningStateByOracleLastMove(State& state, const PathEncoding& path,
					  Move& best_move, Move last_move,
					  unsigned short& oracle_age)
      {
	assert(state.getTurn() == P);
	if ((! last_move.isNormal()) || last_move.isDrop())
	  return false;

	const PieceStand black_stand = state.getHash().blackStand();
	const CheckHashRecord *guide 
	  = get(P).oracles_last_move.findOracle(state, last_move, black_stand,
						oracle_age);
	ProofOracleAttack<P> oracle(guide);
	return isWinningStateByOracle(state, path, best_move, oracle);
      }
      bool isWinningStateByOracleLastMove(State& state, const PathEncoding& path,
					  Move& best_move, Move last_move,
					  unsigned short& age)
      {
	if (state.getTurn() == BLACK)
	  return isWinningStateByOracleLastMove<BLACK>
	    (state, path, best_move, last_move, age);
	return isWinningStateByOracleLastMove<WHITE>
	  (state, path, best_move, last_move, age);
      }
      /**
       * @return 相手玉が詰み
       * @param oracle_age 入力:既に試したoracleの数，出力:returnまでに試したoracleの数. (oracleは順にならんでいるので増えたものだけ試す)
       */
      template <Player P>
      bool isWinningState(int node_limit, State& state, const PathEncoding& path,
			  Move& best_move, unsigned short& castle_oracle_age,
			  Move last_move=Move::INVALID())
      {
	assert(state.getTurn() == P);
	assert(path.getTurn() == P);
	unsigned short last_move_oracle_age = 0;
#ifdef USE_ORACLE
	if (isWinningStateByOracleLastMove<P>(state, path, best_move, last_move,
					      last_move_oracle_age))
	  return true;
	if (isWinningStateByOracle<P>(state, path, best_move, castle_oracle_age))
	  return true;
	if (node_limit > disproof_oracle_record_limit)
	{
	  unsigned short disproof_age=0; // TODO
	  if (isNotWinningStateByOracle<P>(state, path, disproof_age))
	    return false;
	}
#endif
	const ProofDisproof proof_disproof 
	  = get(P).searcher.template hasCheckmateMove<P>(state, path, node_limit, best_move);
	if (proof_disproof.isCheckmateSuccess())
	{
	  assert(best_move.isValid());
	  ++proof_by_search;
#ifdef USE_ORACLE
	  const CheckHashRecord *record 
	    = get(P).searcher.getTable().find(state.getHash());
	  assert(record);
	  get(P).oracles.addProofOracle(state, record);
	  if (last_move.isNormal() && (! last_move.isDrop()))
	  {
	    get(P).oracles_last_move.addOracle(state, last_move, record);
	  }
#endif
	  return true;
	}
	if (proof_disproof.isCheckmateFail())
	{
	  ++disproof_by_search;
#ifdef USE_ORACLE
	  if (node_limit > disproof_oracle_record_limit)
	  {
	    const CheckHashRecord *record 
	      = get(P).searcher.getTable().find(state.getHash());
	    assert(record);
	    get(P).oracles.addDisproofOracle(state, record);
	  }
#endif
	}
	else
	{
	  ++unknown_by_search;
	}
	return false;
      }
      bool isWinningStateSlow(int node_limit, State& state, const PathEncoding& path,
			      Move& best_move, unsigned short& castle_oracle_age,
			      Move last_move=Move::INVALID());
      bool isWinningStateSlow(int node_limit, State& state, const PathEncoding& path,
			      Move& best_move, Move last_move=Move::INVALID())
      {
	unsigned short dummy_age;
	return isWinningStateSlow(node_limit, state, path, best_move, 
				  dummy_age, last_move);
      }
      /**
       * @return 自玉が詰み
       * 条件: 自玉に王手がかかっていること
       * @param P 手番 
       * @param oracle_age 入力:既に試したoracleの数，出力:returnまでに試したoracleの数. (oracleは順にならんでいるので増えたものだけ試す)
       */
      template <Player P>
      bool isLosingState(int node_limit, State& state, const PathEncoding& path,
			 unsigned short& castle_oracle_age,
			 Move last_move=Move::INVALID())
      {
	assert(state.getTurn() == P);
	assert(path.getTurn() == P);
	const Player attacker = PlayerTraits<P>::opponent;
	OraclePool& oracles = get(attacker).oracles_after_attack;
#ifdef USE_ORACLE
	const PieceStand black_stand = state.getHash().blackStand();
	const CheckHashRecord *guide 
	  = oracles.findProofOracle(state, black_stand, castle_oracle_age);
	ProofOracleDefense<attacker> oracle(guide);
	if (oracle.isValid())
	{
	  if (get(attacker).prover.proofLose(state, path, oracle, last_move))
	  {
	    ++proof_by_oracle;
	    return true;
	  }
	  ++unknown_by_oracle;
	}
#endif
	const ProofDisproof proof_disproof = get(attacker).searcher.template 
	  hasEscapeMove<attacker>(state, path, node_limit, last_move);
	if (proof_disproof.isCheckmateSuccess())
	{
	  ++proof_by_search;
#ifdef USE_ORACLE
	  const CheckHashRecord *record
	    = get(attacker).searcher.getTable().find(state.getHash());
	  assert(record);
	  oracles.addProofOracle(state, record);
#endif
	  return true;
	}
	++unknown_by_search;
	return false;
      }
      bool isLosingStateSlow(int node_limit, State& state, 
			     const PathEncoding& path, 
			     unsigned short& castle_oracle_age,
			     Move last_move=Move::INVALID());
      bool isLosingStateSlow(int node_limit, State& state, 
			     const PathEncoding& path, 
			     Move last_move=Move::INVALID())
      {
	unsigned short dummy_age;
	return isLosingStateSlow(node_limit, state, path, dummy_age, last_move);
      }

      const checkmate_t& searcher(Player P) const { return get(P).searcher; }
      const table_t& getTable(Player P) const { return get(P).table; }
      table_t& getTable(Player P)  { return get(P).table; }
    };

  } // namespace checkmate
  using checkmate::DualCheckmateSearcher;
} // namespace osl

#endif /* _DUALCHECKMATESEARCHER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
