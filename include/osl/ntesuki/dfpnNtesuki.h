/* dfpnNtesuki.h
 */
#ifndef _NTESUKI_DFPN_NTESUKI
#define _NTESUKI_DFPN_NTESUKI
#include "osl/state/hashEffectState.h"

#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/ntesuki/ntesukiExceptions.h"
#include "osl/container/moveVector.h"
#include "osl/move_generator/escape.h"
#include "osl/move_action/store.h"
#include "osl/move_action/safeFilter.h"
#include "osl/apply_move/applyMoveWithPath.h"

#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/checkmate/dominanceTable.h"
#include "osl/ntesuki/ntesukiCheckmateReason.h"

#include <string>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <unistd.h>
#include <sstream>

#define DOMINANCE_BY_DEFENDERS_LAST_TO 1
//#define GHI
//#define GHI0

namespace osl
{
  namespace ntesuki
  {

    template <typename State,
	      typename GetAttackMoves,
	      typename GetDefenseMoves>
    class
    DfpnNtesukiSearcher
    {
      State& state;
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
      
      PathEncoding path;
      PdNtesukiResult result;
      PdNtesukiTable table;
      DualCheckmateSearcher<DominanceTable> checkmate_searcher;
      NtesukiCheckmateReason ntesukiCheckmateReason;
      template<class Search,Player P> class AttackHelper;
      template<class Search,Player P> class DefenseHelper;

      class KeyVector : public FixedCapacityVector<HashKey,Move::MaxUniqMoves>
      {
      public:
      };

    public:
      unsigned int blockByAttackBack;
      unsigned int blockByPass;

      static const int NtesukiNotFound = -1;
      static const unsigned int INITIAL_PROOF_LIMIT =
      ProofDisproof::PROOF_LIMIT - 1;
      static const unsigned int INITIAL_DISPROOF_LIMIT =
      ProofDisproof::DISPROOF_LIMIT - 1;

      DfpnNtesukiSearcher(State& state,
			  unsigned int table_limit,
			  bool verbose,
			  int maxPass = PdNtesukiRecord::SIZE);

      /**
       * 初めて訪ずれた攻撃側のノードの設定
       * @param record 設定をすべきノード
       */
      template <Player P>
      void setUpAttackNode(PdNtesukiRecord *record, int passLeft);

      /**
       * 攻撃側の処理
       */
      template <Player P>
      void attack(unsigned int proofLimit, unsigned int disproofLimit,
		  const unsigned int passLeft, unsigned short distance,
		  const KeyVector& keys);

      /**
       * 初めて訪ずれた防御側のノードの設定
       * @param record 設定をすべきノード
       */
      template <Player P>
      void setUpDefenseNode(PdNtesukiRecord *record, int passLeft,
			    Position last_to);

      /**
       * 防御に関する計算
       */
      template <Player P>
      void defense(unsigned int proofLimit, unsigned int disproofLimit,
		   unsigned int passLeft, Position last_to,
		   unsigned short distance, const KeyVector& keys);

      /* ======================
       * 外から呼ばれる関数
       */
      template <Player P> int search();

      int searchSlow(Player P, int rnl = 160000)
      {
	read_node_limit = rnl;
	if (P == BLACK)
	  return search<BLACK>();
	else
	  return search<WHITE>();
      }

      int getNodeCount() const { return node_count; }

      PdNtesukiTable& getTable() { return table; }

      DualCheckmateSearcher<DominanceTable>&
      getCheckmater()
      {
	return checkmate_searcher;
      }
    };
  } //ntesuki
} //osl
#endif /* _NTESUKI_DFPN_NTESUKI */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
