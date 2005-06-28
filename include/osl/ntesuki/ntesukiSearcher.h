/* ntesukiSearcher.h
 */
#ifndef _NTESUKI_SEACHER
#define _NTESUKI_SEACHER
#include "osl/state/numEffectState.h"
#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"

#include "osl/ntesuki/ntesukiExceptions.h"
#include "osl/container/moveVector.h"
#include "osl/ntesuki/ntesukiSimulationSearcher.h"

#include <string>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <unistd.h>
#include <sstream>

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
      NtesukiAttackMoveGenerator *gam;
      NtesukiDefenseMoveGenerator *gdm;
      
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

      volatile bool *stop_flag;
      
      PathEncoding path;
      PdNtesukiResult result;

      PdNtesukiTable table_black, table_white;
      NtesukiSimulationSearcher simulator;
      
      template<class Search,Player P> class AttackHelper;
      template<class Search,Player P> class DefenseHelper;
      template<class Search,Player P> class CallSimulationAttack;
      template<class Search,Player P> class CallSimulationDefense;


      unsigned int blockByAttackBack;
      unsigned int blockByPass;

      static const int NtesukiNotFound = -1;
      static const unsigned int INITIAL_PROOF_LIMIT =
      ProofDisproof::PROOF_LIMIT - 1;
      static const unsigned int INITIAL_DISPROOF_LIMIT =
      ProofDisproof::DISPROOF_LIMIT - 1;

    public:
      NtesukiSearcher(State& state,
		      NtesukiAttackMoveGenerator *gam,
		      NtesukiDefenseMoveGenerator *gdm,
		      unsigned int table_limit,
		      volatile bool *stop_flag,
		      bool verbose,
		      int maxPass = PdNtesukiRecord::SIZE);
      ~NtesukiSearcher();

    private:
      /**
       * 保持している二つの PdNtesukiTable のうち，@param P が
       * 攻撃側である方のものを返す
       */
      template <Player P>
      PdNtesukiTable& getTable();

      /**
       * 攻撃側の処理
       */
      template <Player P>
      void attack(const HashKey& key,
		  unsigned int proofLimit,
		  unsigned int disproofLimit,
		  int pass_left,
		  unsigned short distance,
		  int non_checkmove_count);

      /**
       * 防御に関する計算
       */
      template <Player P>
      void defense(const HashKey& key,
		   unsigned int proofLimit,
		   unsigned int disproofLimit,
		   int pass_left,
		   Position last_to,
		   unsigned short distance,
		   int non_checkmove_count);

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

      PdNtesukiTable& getTableSlow(Player P);
      int getNodeCount() const { return node_count; }

    };
  } //ntesuki
} //osl
#endif /* _NTESUKI_SEACHER */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
