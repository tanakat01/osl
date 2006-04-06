/* ntesukiSearcher.h
 */
#ifndef _NTESUKI_SEACHER_H
#define _NTESUKI_SEACHER_H
#include "osl/state/numEffectState.h"
#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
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

      /** root node で最大何手すきを調べるのか */
      unsigned int maxPass;

      /** 経過をどこまで表示するか */
      bool verbose;

      volatile int *stop_flag;
      
      PathEncoding path;
      typedef std::vector<Move> moves_t;
      moves_t moves_played;
      
      PdNtesukiTable table;
      NtesukiSimulationSearcher simulator;
      //AttackBackOraclePool attackBackOraclePool;
      
      template<class Search,Player P> class AttackHelper;
      template<class Search,Player P> class DefenseHelper;
      template<class Search,Player P> class CallSimulationAttack;
      template<class Search,Player P> class CallSimulationDefense;

      unsigned int blockByAttackBack;
      unsigned int blockByPass;

    public:
      static const int NtesukiNotFound = -1;
      static const int ReadLimitReached = -2;
    private:
      static const unsigned int INITIAL_PROOF_LIMIT =
      ProofDisproof::PROOF_LIMIT / 4;
      static const unsigned int INITIAL_DISPROOF_LIMIT =
      ProofDisproof::DISPROOF_LIMIT / 4;
      unsigned int attack_back_estimated_proof, attack_back_estimated_disproof;
      unsigned int pass_estimated_proof, pass_estimated_disproof;
      unsigned int pass_proof, pass_disproof;

      unsigned int pass_count, pass_success_count;
      unsigned int pass_attack_count, pass_attack_success_count;
      unsigned int sibling_defense_count, sibling_defense_success_count;
      unsigned int sibling_attack_count, sibling_attack_success_count;
      unsigned int isshogi_defense_count, isshogi_defense_success_count;
      unsigned int isshogi_attack_count, isshogi_attack_success_count;
      unsigned int immediate_win, immediate_lose;
      unsigned int attack_back_count;

    public:
      NtesukiSearcher(State& state,
		      NtesukiMoveGenerator *mg,
		      unsigned int table_limit,
		      volatile int *stop_flag,
		      bool verbose,
		      int maxPass = PdNtesukiRecord::SIZE);
      ~NtesukiSearcher();

    private:
      /**
       * 攻撃側の処理
       */
      template <Player P>
      PdNtesukiResult attack(PdNtesukiRecord* record,
			     const PdNtesukiRecord* oracle_attack,
			     const PdNtesukiRecord* oracle_defense,
			     unsigned int proofLimit,
			     unsigned int disproofLimit,
			     int pass_left,
			     unsigned short distance,
			     int non_checkmove_count);

      /**
       * 防御に関する計算
       */
      template <Player P>
      PdNtesukiResult defense(PdNtesukiRecord* record,
			      const PdNtesukiRecord* oracle_attack,
			      const PdNtesukiRecord* oracle_defense,
			      unsigned int proofLimit,
			      unsigned int disproofLimit,
			      int pass_left,
			      unsigned short distance,
			      int non_checkmove_count);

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
       * 受け手の反撃に関する OraclePool を Populate する
       */
      //template <Player P> void populateAttackBackOraclePool(int);

      /**
       * 遅い攻めを除く
       */
      template <Player P> void removeSlowAttack(PdNtesukiRecord* record,
						const PdNtesukiRecord* oracle,
						unsigned short distance,
						unsigned int proof_limit,
						unsigned int disproof_limit,
						int pass_left);
      /**
       * 受け手番で，ある手が Success だとわかった場合，
       * 他の手も同様に Success にならないか Simulaition で調べる.
       * 現在 $\lambda^n$ 探索中の場合には，原則 $\lambda^(n-1)$ move の場合には調べない.
       *
       * e.g. 必至探索中には王手は調べない.
       */
      template <Player P> void simulateSiblingsSuccess(PdNtesukiRecord *record,
						       PdNtesukiRecord *record_best,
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
      template <Player P> void simulateSiblingsFail(PdNtesukiRecord *record,
						    PdNtesukiRecord *record_best,
						    int pass_left,
						    unsigned short distance,
						    unsigned int& success_count,
						    unsigned int& total_count);
      /**
       * 受け手の局面で，詰めろがかかっているか確認する
       */
      template <Player P> bool verifyNtesuki(PdNtesukiRecord* record,
					     unsigned short distance,
					     unsigned int proof_limit,
					     unsigned int disproof_limit,
					     int pass_left);
      /**
       * 無駄合候補が本当に無駄合が調べる
       */
      template <Player P> void handleInterpose(PdNtesukiRecord *record,
					       int distance,
					       int pass_left);

    public:
      /* ======================
       * 外から呼ばれる関数
       */
      template <Player P> int search();

      int searchSlow(Player attacker, int rnl = 160000)
      {
	read_node_limit = rnl;
	if (attacker == BLACK)
	  return search<BLACK>();
	else
	  return search<WHITE>();
      }

      PdNtesukiTable& getTable();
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
