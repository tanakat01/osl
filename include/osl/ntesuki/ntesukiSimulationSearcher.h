/* dfpnnteskiSimulation.h
 */
#ifndef _NTESUKI_DFPN_NTESUKI_SIMULATION
#define _NTESUKI_DFPN_NTESUKI_SIMULATION
#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/checkmate/dominanceTable.h"

namespace osl
{
  namespace ntesuki
  {
    template <typename State,
	      typename GetAttackMoves,
	      typename GetDefenseMoves>
    class
    NtesukiSimulationSearcher
    {
      /** 現在までに何ノード読んだか */
      unsigned int node_count;
      /** 経過をどこまで表示するか */
      bool verbose;
      bool debug;

      typedef DualCheckmateSearcher<State, DominanceTable> check_t;
      PathEncoding path;
      PdNtesukiResult result;
      State& state;
      PdNtesukiTable& table;
      check_t& checkmate_searcher;

      /*
       * helpers
       */
      template <class Searcher, Player P> class AttackHelper;
      template <class Searcher, Player P> class DefenseHelper;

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
      NtesukiSimulationSearcher(State& state,
				PdNtesukiTable& table,
				check_t& checkmate_searcher,
				bool verbose = false);
      ~NtesukiSimulationSearcher();

      /**
       * Start simulation to disproof, P as Attacker.
       * @return true, if the simulation succeeds
       */
      template <Player P>
      bool
      startFromDefense(const HashKey& key,
		       const HashKey& key_orig,
		       const unsigned int passLeft,
		       unsigned short distance)
      {
	abort();
	//defenseForDisroof<PlayerTraits<P>::opponent>(key, key_orig, passLeft, distance);
	return result.isCheckmateSuccess();
      }
      /**
       * Start simulation to proof, P as Attacker.
       * @return true, if the simulation succeeds
       */
      template <Player P>
      bool
      startFromAttack(const HashKey& key,
		      const HashKey& key_orig,
		      const unsigned int passLeft,
		      unsigned short distance)
      {
	attackForProof<P>(key, key_orig, passLeft, distance);
	return result.isCheckmateSuccess();
      }

    };
  } //ntesuki
} //osl
#endif /* _NTESUKI_DFPN_NTESUKI_SIMULATION */

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
