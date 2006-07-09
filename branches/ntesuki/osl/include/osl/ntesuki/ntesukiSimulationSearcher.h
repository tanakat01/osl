/* ntesukiSimulationSearcher.h
 */
#ifndef __NTESUKI_SIMULATION_SEARCHER_H
#define __NTESUKI_SIMULATION_SEARCHER_H
#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "ntesukiExceptions.h"
#include "enhancements.h"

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
      unsigned int light_proof_success_count;
      unsigned int disproof_count;
      unsigned int disproof_success_count;
    public:
      bool debug;
    private:
      PdNtesukiResult result;
      state_t& state;
      NtesukiMoveGenerator *mg;
      PathEncoding& path;
      PdNtesukiTable& table;
      PdNtesukiRecord::ISScheme isscheme;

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
      isSafeMove(const Move move,
		 int pass_left);

      template <Player P>
      Move
      adjustMove(Move candidate) const
      {
	assert(candidate.isValid());
	if (! candidate.isDrop())
	{
	  const Ptype existing = state.getPieceOnBoard(candidate.to()).ptype();
	  candidate.setCapturePtype(existing);
	}
	return candidate;
      }
      
      /**
       * Proof 攻撃に関する計算
       */
      template <Player P>
      void attackForProof(PdNtesukiRecord* record,
			  const PdNtesukiRecord* record_orig,
			  const unsigned int passLeft,
			  unsigned short distance,
			  const Move last_move);
      /**
       * Disproof 防御に関する計算
       */
      template <Player P>
      void defenseForProof(PdNtesukiRecord* record,
			   const PdNtesukiRecord* record_orig,
			   const unsigned int passLeft,
			   unsigned short distance,
			   const Move last_move);
      /**
       * Disproof 攻撃に関する計算
       */
      template <Player P>
      void attackForDisproof(PdNtesukiRecord* record,
			     const PdNtesukiRecord* record_orig,
			     const unsigned int passLeft,
			     unsigned short distancee,
			     const Move last_move);
      /**
       * Disproof 防御に関する計算
       */
      template <Player P>
      void defenseForDisproof(PdNtesukiRecord* record,
			      const PdNtesukiRecord* record_orig,
			      const unsigned int passLeft,
			      unsigned short distance,
			      const Move last_move);

    public:
      NtesukiSimulationSearcher(state_t& state,
				NtesukiMoveGenerator *mg,
				PathEncoding& path,
				PdNtesukiTable& table,
				PdNtesukiRecord::ISScheme ischeme,
				bool verbose = false);
      ~NtesukiSimulationSearcher();

      /**
       * Start simulation to proof, P as Attacker.
       * @return true, if checkmate is proven
       */
      template <Player P>
      bool
      startFromAttackProof(PdNtesukiRecord* record,
			   const PdNtesukiRecord* record_orig,
			   const unsigned int passLeft,
			   unsigned short distance,
			   const Move last_move);

      /**
       * Start simulation to proof, P as Defender.
       * @return true, if checkmate is proven
       */
      template <Player P>
      bool
      startFromDefenseProof(PdNtesukiRecord* record,
			    const PdNtesukiRecord* record_orig,
			    const unsigned int passLeft,
			    unsigned short distance,
			    const Move last_move);

      /**
       * Start simulation to disproof, P as Attacker.
       * @return true, if nocheckmate is proven
       */
      template <Player P>
      bool
      startFromAttackDisproof(PdNtesukiRecord* record,
			      const PdNtesukiRecord* record_orig,
			      const unsigned int passLeft,
			      unsigned short distance,
			      const Move last_move);

      /**
       * Start simulation to disproof, P as Defender.
       * @return true, if nocheckmate is proven
       */
      template <Player P>
      bool
      startFromDefenseDisproof(PdNtesukiRecord* record,
			       const PdNtesukiRecord* record_orig,
			       const unsigned int passLeft,
			       unsigned short distance,
			       const Move last_move);

      unsigned int nodeCount() const { return node_count; }
    };
  } //ntesuki
} //osl
#endif /* _NTESUKI_SIMULATION_SEARCHER_H */

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
