/* ntesukiSearcher.h
 */
#ifndef _NTESUKI_SEACHER_H
#define _NTESUKI_SEACHER_H
#include "osl/state/numEffectState.h"
#include "osl/ntesuki/ntesukiTable.h"
#include "osl/ntesuki/ntesukiRecord.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"

#include "osl/ntesuki/ntesukiExceptions.h"
#include "osl/container/moveVector.h"
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
//#include "osl/ntesuki/attackBackOraclePool.h"

#include <osl/stl/vector.h>

namespace osl
{
  namespace ntesuki
  {
    class
    NtesukiSearcher
    {
    public:
      typedef NumEffectState State;

    private:
      State& state;

      /** Move Generator */
      NtesukiMoveGenerator *mg;
      
      /** 現在までに何ノード読んだか */
      unsigned int node_count;
      /** 最大何ノードまで読むか */
      unsigned int read_node_limit;
      
      /** root node の何手すきを調べているのか */
      unsigned int passLimit;

      /** 経過をどこまで表示するか */
      bool verbose;

      /** 探索を途中で強制的に終了させるための flag */
      volatile int *stop_flag;

      /** ルートから現在探索中のノードまでの path の hash値 */
      PathEncoding path;

      /** ルートから現在探索中のノードまでの move */
      typedef std::vector<Move> moves_t;
      moves_t moves_played;
      
      /** ルートから現在探索中のノードまでの局面 */
      typedef std::vector<NtesukiRecord *> nodes_t;
      nodes_t nodes_played;
      
      NtesukiTable table;
      NtesukiSimulationSearcher simulator;

      /**
       * 探索を調整するための変数.
       */
      /** root node で最大何手すきを調べるのか */
      unsigned int max_pass;

    public:
      static bool delay_non_pass;
      static bool ptt_invalid_defense;

      static bool delay_interpose;
      static bool delay_nopromote;

      static bool ptt_siblings_fail;
      static bool ptt_siblings_success;

      static bool ptt_uncle;

    private:
      /** Iterative widening の scheme */
      NtesukiRecord::IWScheme iwscheme;
      /** Player selection の scheme */
      NtesukiRecord::PSScheme psscheme;
      /** Inversion searching の scheme */
      NtesukiRecord::ISScheme isscheme;

      /** 詰めろな手に関する cost */
      int tsumero_cost;

      /** 詰めろな手に関する証明数の予測値 */
      int tsumero_estimate;

      template<class Search,Player P> class AttackHelper;
      template<class Search,Player P> class DefenseHelper;
      template<class Search,Player P> class CallSimulationAttack;
      template<class Search,Player P> class CallSimulationDefense;

      /* statistic information */
      unsigned int blockByAttackBack;
      unsigned int blockByPass;
      unsigned int attack_node_count;
      unsigned int attack_node_under_attack_count;
      unsigned int attack_node_moves_count;
      unsigned int defense_node_count;
      unsigned int defense_node_under_attack_count;
      unsigned int defense_node_moves_count;
      unsigned int pass_count, pass_success_count;
      unsigned int pass_attack_count, pass_attack_success_count;
      unsigned int sibling_defense_count, sibling_defense_success_count;
      unsigned int sibling_attack_count, sibling_attack_success_count;
      unsigned int isshogi_defense_count, isshogi_defense_success_count;
      unsigned int isshogi_attack_count, isshogi_attack_success_count;
      unsigned int immediate_win, immediate_lose;
      unsigned int attack_back_count;
      unsigned int proof_without_inversion_count, proof_AND_count, disproof_by_inversion_count;

    public:
      static const int NtesukiNotFound = -1;
      static const int ReadLimitReached = -2;
    private:
      static const unsigned int INITIAL_PROOF_LIMIT =
      ProofDisproof::PROOF_LIMIT / 4;
      static const unsigned int INITIAL_DISPROOF_LIMIT =
      ProofDisproof::DISPROOF_LIMIT / 4;

      /**
       * 攻撃側の処理
       */
      template <Player P>
      NtesukiResult attack(NtesukiRecord* record,
			     const NtesukiRecord* oracle_attack,
			     const NtesukiRecord* oracle_defense,
			     unsigned int proofLimit,
			     unsigned int disproofLimit,
			     int pass_left,
			     unsigned short distance,
			     int non_checkmove_count,
			     const Move last_move);

      /**
       * 防御に関する計算
       */
      template <Player P>
      NtesukiResult defense(NtesukiRecord* record,
			      const NtesukiRecord* oracle_attack,
			      const NtesukiRecord* oracle_defense,
			      unsigned int proofLimit,
			      unsigned int disproofLimit,
			      int pass_left,
			      unsigned short distance,
			      int non_checkmove_count,
			      const Move last_move);


      template <Player P>
      class StateModifier
      {
	NumEffectState& state;
	NumEffectState state_orig;
	bool verbose;

	static const int Ptype_Variance = 6; /** 考慮する Ptype の種類の数 */
	typedef CArray<int,Ptype_Variance> hand_t;

	vector<hand_t> success_hand_list;
	static const Ptype ptype[Ptype_Variance];
	hand_t handed, max_handed;
      public:
	StateModifier(NumEffectState& state, bool verbose);
	bool next(bool);
      };

      /**
       * 受け手番で，ある手が Success だとわかった場合，
       * 他の手も同様に Success にならないか Simulaition で調べる.
       * 現在 $\lambda^n$ 探索中の場合には，原則 $\lambda^(n-1)$ move の場合には調べない.
       *
       * e.g. 必至探索中には王手は調べない.
       */
      template <Player P> void simulateSiblingsSuccess(NtesukiRecord *record,
						       NtesukiRecord *record_best,
						       int pass_left,
						       unsigned short distance,
						       unsigned int& success_count,
						       unsigned int& total_count);

      /**
       * 受け手番で，ある手が Success だとわかった場合，
       * 他の手も同様に Success にならないか Simulaition で調べる.
       * 現在 $\lambda^n$ 探索中の場合には，原則 $\lambda^(n-1)$ move の場合には調べない.
       *
       * e.g. 必至探索中には王手は調べない.
       */
      template <Player P> void simulateSiblingsFail(NtesukiRecord *record,
						    NtesukiRecord *record_best,
						    int pass_left,
						    unsigned short distance,
						    unsigned int& success_count,
						    unsigned int& total_count);
      /**
       * 無駄合候補が本当に無駄合が調べる
       */
      template <Player P> void handleInterpose(NtesukiRecord *record,
					       int distance,
					       int pass_left);

    public:
      /* ======================
       * 外から呼ばれる関数
       */
      NtesukiSearcher(State& state,
		      NtesukiMoveGenerator *mg,
		      unsigned int table_limit,
		      volatile int *stop_flag,
		      bool verbose,
		      int maxPass = NtesukiRecord::SIZE,
		      NtesukiRecord::IWScheme iwscheme = NtesukiRecord::pn_iw,
		      NtesukiRecord::PSScheme psscheme = NtesukiRecord::no_ps,
		      NtesukiRecord::ISScheme isscheme = NtesukiRecord::no_is,
		      int tsumero_cost = 0,
		      int tsumero_estimate = 0);
      ~NtesukiSearcher();


      template <Player P> int search();

      int searchSlow(Player attacker, int rnl = 160000)
      {
	read_node_limit = rnl;
	if (attacker == BLACK)
	  return search<BLACK>();
	else
	  return search<WHITE>();
      }

      NtesukiTable& getTable();
      int getNodeCount() const { return node_count; }
      bool exceedReadNodeLimit() const {return node_count > read_node_limit;}

    };
  } //ntesuki
} //osl

#endif /* _NTESUKI_SEACHER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
