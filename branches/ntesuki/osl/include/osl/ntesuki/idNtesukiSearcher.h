/* idNtesukiSearcher.h
 */
#ifndef _ID_NTESUKI_SEACHER_H
#define _ID_NTESUKI_SEACHER_H
#include "osl/state/numEffectState.h"
#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"

#include "osl/ntesuki/ntesukiExceptions.h"
#include "osl/container/moveVector.h"
#include "osl/ntesuki/ntesukiSimulationSearcher.h"

#include <osl/stl/vector.h>

namespace osl
{
  namespace ntesuki
  {
    class
    IdNtesukiSearcher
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
      PdNtesukiResult result;
      
      PdNtesukiTable table;
      NtesukiSimulationSearcher simulator;
      
      template<class Search,Player P> class AttackHelper;
      template<class Search,Player P> class DefenseHelper;
      template<class Search,Player P> class CallSimulationAttack;
      template<class Search,Player P> class CallSimulationDefense;

      unsigned int blockByAttackBack;
      unsigned int blockByPass;


      unsigned int pass_count, pass_success_count;
      unsigned int pass_attack_count, pass_attack_success_count;

    public:
      static const int NtesukiNotFound = -1;
      static const int ReadLimitReached = -2;

      IdNtesukiSearcher(State& state,
			NtesukiMoveGenerator *mg,
			unsigned int table_limit,
			volatile int *stop_flag,
			bool verbose,
			int maxPass = PdNtesukiRecord::SIZE);
      ~IdNtesukiSearcher();

    private:
      /**
       * 攻撃側の処理
       */
      template <Player P>
      void attack(PdNtesukiRecord* record,
		  unsigned int depth,
		  unsigned int depth_left,
		  const int pass_left,
		  unsigned short distance);

      /**
       * 防御に関する計算
       */
      template <Player P>
      void defense(PdNtesukiRecord* record,
		   unsigned int depth,
		   unsigned int depth_limit,
		   const int pass_left,
		   unsigned short distance);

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
#endif /* _NTESUKI_SEACHER */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
