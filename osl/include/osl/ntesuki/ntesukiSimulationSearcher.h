/* dfpnnteskiSimulation.h
 */
#ifndef _NTESUKI_DFPN_NTESUKI_SIMULATION
#define _NTESUKI_DFPN_NTESUKI_SIMULATION
#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"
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

      /** Simulation 結果の統計 */
      unsigned int proof_count;
      unsigned int proof_success_count;
      unsigned int disproof_count;
      unsigned int disproof_success_count;
    public:
      bool debug;
    private:

      PdNtesukiResult result;
      state_t& state;
      NtesukiAttackMoveGenerator *gam;
      NtesukiDefenseMoveGenerator *gdm;
      PathEncoding& path;
      PdNtesukiTable& table;

      /*
       * helpers
       */
      template <class Searcher, Player P> class AttackHelperProof;
      template <class Searcher, Player P> class DefenseHelperProof;
      template <class Searcher, Player P> class AttackHelperDisproof;
      template <class Searcher, Player P> class DefenseHelperDisproof;

      /* Utilities
       */
      const NtesukiMove* find_move(const NtesukiMove& move, const NtesukiMoveList &moves)
      {
	for (NtesukiMoveList::const_iterator move_it = moves.begin();
	     move_it != moves.end(); move_it++)
	{
	  if (*move_it == move) return &(*move_it);
	}
	return NULL;
      }

      template<Player P>
      bool
      isSafeMove(const NtesukiMove& move,
		 bool under_attack,
		 PdNtesukiRecord* record,
		 int pass_left);
      /**
       * Proof 攻撃に関する計算
       */
      template <Player P>
      void attackForProof(const HashKey& key,
			  PdNtesukiRecord* record,
			  const PdNtesukiRecord* record_orig,
			  const unsigned int passLeft,
			  unsigned short distance);
      /**
       * Disproof 防御に関する計算
       */
      template <Player P>
      void defenseForProof(const HashKey& key,
			   PdNtesukiRecord* record,
			   const PdNtesukiRecord* record_orig,
			   const unsigned int passLeft,
			   unsigned short distance,
			   Position last_to);
      /**
       * Disproof 攻撃に関する計算
       */
      template <Player P>
      void attackForDisproof(const HashKey& key,
			     PdNtesukiRecord* record,
			     const PdNtesukiRecord* record_orig,
			     const unsigned int passLeft,
			     unsigned short distance);
      /**
       * Disproof 防御に関する計算
       */
      template <Player P>
      void defenseForDisproof(const HashKey& key,
			      PdNtesukiRecord* record,
			      const PdNtesukiRecord* record_orig,
			      const unsigned int passLeft,
			      unsigned short distance,
			      Position last_to);

    public:
      NtesukiSimulationSearcher(state_t& state,
				NtesukiAttackMoveGenerator *gam,
				NtesukiDefenseMoveGenerator *gdm,
				PathEncoding& path,
				PdNtesukiTable& table,
				bool verbose = false);
      ~NtesukiSimulationSearcher();

      /**
       * Start simulation to proof, P as Attacker.
       * @return true, if checkmate is proven
       */
      template <Player P>
      bool
      startFromAttackProof(const HashKey& key,
			   PdNtesukiRecord* record,
			   const PdNtesukiRecord* record_orig,
			   const unsigned int passLeft,
			   unsigned short distance);

      /**
       * Start simulation to proof, P as Defender.
       * @return true, if checkmate is proven
       */
      template <Player P>
      bool
      startFromDefenseProof(const HashKey& key,
			    PdNtesukiRecord* record,
			    const PdNtesukiRecord* record_orig,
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
			      PdNtesukiRecord* record,
			      const PdNtesukiRecord* record_orig,
			      const unsigned int passLeft,
			      unsigned short distance);

      /**
       * Start simulation to disproof, P as Defender.
       * @return true, if nocheckmate is proven
       */
      template <Player P>
      bool
      startFromDefenseDisproof(const HashKey& key,
			       PdNtesukiRecord* record,
			       const PdNtesukiRecord* record_orig,
			       const unsigned int passLeft,
			       unsigned short distance,
			       const Position& last_to);

      unsigned int nodeCount() const { return node_count; }
    };
  } //ntesuki
} //osl
#endif /* _NTESUKI_DFPN_NTESUKI_SIMULATION */

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
