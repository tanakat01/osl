/* dfpnnteskiSimulation.h
 */
#ifndef _NTESUKI_DFPN_NTESUKI_SIMULATION
#define _NTESUKI_DFPN_NTESUKI_SIMULATION
#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/checkmate/dominanceTable.h"
#include "ntesukiExceptions.h"

typedef osl::state::NumEffectState state_t;

namespace osl
{
  namespace ntesuki
  {
    class
    NtesukiSimulationSearcher
    {
      /** 現在までに何ノード読んだか */
      unsigned int node_count;
      /** 経過をどこまで表示するか */
      bool verbose;
    public:
      bool debug;
    private:

      typedef DualCheckmateSearcher<DominanceTable> check_t;
      PdNtesukiResult result;
      state_t& state;
      NtesukiAttackMoveGenerator *gam;
      NtesukiDefenseMoveGenerator *gdm;
      PathEncoding& path;
      PdNtesukiTable& table_black;
      PdNtesukiTable& table_white;
      check_t& checkmate_searcher;

      /*
       * helpers
       */
      template <class Searcher, Player P> class AttackHelperProof;
      template <class Searcher, Player P> class DefenseHelperProof;
      template <class Searcher, Player P> class AttackHelperDisproof;
      template <class Searcher, Player P> class DefenseHelperDisproof;

      /* Utilities
       */
      bool find_move(const NtesukiMove& move, const NtesukiMoveList &moves)
      {
	for (size_t i = 0; i < moves.size(); ++i)
	  if (move == moves[i]) return true;
	return false;
      }

      template<Player P>
      PdNtesukiTable &
      getTable()
      {
	return (P == BLACK) ? table_black : table_white;
      }

      /**
       * Proof 攻撃に関する計算
       */
      template <Player P>
      void attackForProof(const HashKey& key,
			  const HashKey& key_orig,
			  const unsigned int passLeft,
			  unsigned short distance);
      /**
       * Disproof 防御に関する計算
       */
      template <Player P>
      void defenseForProof(const HashKey& key,
			   const HashKey& key_orig,
			   const unsigned int passLeft,
			   unsigned short distance,
			   Position last_to);
      /**
       * Disproof 攻撃に関する計算
       */
      template <Player P>
      void attackForDisproof(const HashKey& key,
			     const HashKey& key_orig,
			     const unsigned int passLeft,
			     unsigned short distance);
      /**
       * Disproof 防御に関する計算
       */
      template <Player P>
      void defenseForDisproof(const HashKey& key,
			      const HashKey& key_orig,
			      const unsigned int passLeft,
			      unsigned short distance,
			      Position last_to);

    public:
      NtesukiSimulationSearcher(state_t& state,
				NtesukiAttackMoveGenerator *gam,
				NtesukiDefenseMoveGenerator *gdm,
				PathEncoding& path,
				PdNtesukiTable& table_black,
				PdNtesukiTable& table_white,
				check_t& checkmate_searcher,
				bool verbose = false);
      ~NtesukiSimulationSearcher();

      /**
       * Start simulation to proof, P as Attacker.
       * @return true, if the simulation succeeds
       */
      template <Player P>
      bool
      startFromAttackProof(const HashKey& key,
			   const HashKey& key_orig,
			   const unsigned int passLeft,
			   unsigned short distance);

      /**
       * Start simulation to proof, P as Attacker.
       * @return true, if the simulation succeeds
       */
      template <Player P>
      bool
      startFromDefenseProof(const HashKey& key,
			    const HashKey& key_orig,
			    const unsigned int passLeft,
			    unsigned short distance,
			    const Position& last_to);

      /**
       * Start simulation to disproof, P as Attacker.
       * @return true, if nocheckmate is proven
       */
      template <Player P>
      bool
      startFromAttackDisproof(const HashKey& key,
			      const HashKey& key_orig,
			      const unsigned int passLeft,
			      unsigned short distance)
      {
	const Player attacker = P;
	PdNtesukiRecord *record_orig =
	  getTable<attacker>().find(key_orig, Position::STAND());
	ntesuki_assert(record_orig);
	if (!record_orig->getPdNtesukiResult(passLeft).isCheckmateFail())
	  return false;

	attackForDisproof<P>(key, key_orig, passLeft, distance);
	return result.isCheckmateFail();
      }

      /**
       * Start simulation to disproof, P as Attacker.
       * @return true, if nocheckmate is proven
       */
      template <Player P>
      bool
      startFromDefenseDisproof(const HashKey& key,
			       const HashKey& key_orig,
			       const unsigned int passLeft,
			       unsigned short distance,
			       const Position& last_to)
      {
	const Player attacker = PlayerTraits<P>::opponent;
	PdNtesukiRecord *record_orig =
	  getTable<attacker>().find(key_orig, Position::STAND());
	ntesuki_assert(record_orig);
	if (!record_orig->getPdNtesukiResult(passLeft).isCheckmateFail())
	  return false;

	defenseForDisproof<P>(key, key_orig, passLeft,
			      distance, last_to);
	return result.isCheckmateFail();
      }

      unsigned int nodeCount() const { return node_count; }
    };
  } //ntesuki
} //osl
#endif /* _NTESUKI_DFPN_NTESUKI_SIMULATION */

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
