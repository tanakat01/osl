#ifndef _CHECKMATE_SEARHCER_H
#define _CHECKMATE_SEARHCER_H
#include "osl/checkmate/proofDisProof.h"
#include "osl/checkmate/checkHashTable.h"
#include "osl/checkmate/checkMoveList.h"
#include "osl/ptype.h"
#include "osl/move.h"
#include <cstddef>

#ifndef CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT
#define CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT 5000000
#endif

namespace osl
{
  namespace checkmate
  {
    class CheckMove;
    class CheckMoveList;
    class CheckHashRecord;
    /**
     * dfpn^+ extension.
     *
     * - extension by Kishimoto
     *   - avoid GHI problem by path-encoding and smulation
     *   - decrease ratio of re-extension of interior nodes
     * - evaluation functions
     *   - more pieces -> less proof number (Kishimoto)
     * @param State EffectStateで、かつHashStateである必要はあるが、EvalStateで
     * ある必要はない
     * @param P 攻撃側プレイヤー
     */
    template<Player P,typename State>
    class CheckmateSearcher{
      State *state;		// acquaintance, delete しないこと
      CheckHashTable& table;
      size_t nodeCount;
      size_t totalNodeCount;
      const size_t totalNodeLimit;
      size_t searchNodeLimit;
      /** ループ対策をするモード */
      bool antiLoopHack;
      bool verboseDestructor;
      void clearNodeCount(){ totalNodeCount+=nodeCount; nodeCount=0; }
    public:
      /** root からの距離. Child{Attack,Defense}Helper からアクセスできるように
       とりあえずpublic にする．*/
      int distance;
    public:
      explicit CheckmateSearcher(CheckHashTable& t,
				 size_t limit=CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT,
				 bool verboseDestructor=true);
      ~CheckmateSearcher();
      size_t getTotalNodeCount() const { return totalNodeCount; }
      bool verbose() const { return verboseDestructor; }
    
      /**
       * stateがPから詰む局面かを返す
       * stateの手番はPと一致しているという前提
       * @param searchNodeLimit 探索するnode数の目安
       * Successの時はbestMoveにその手を
       * 当然 best の手となる．
       */
      ProofDisProof hasCheckmateMove(State & state,size_t searchNodeLimit,
				     Move& bestMove);
      /**
       * stateがPによって詰んでいる局面かを返す
       * 今のところ打ち歩詰めには対応していない
       * 王手がかかっていない時には呼ばない
       * stateの手番はalt(P)と一致しているという前提
       * stateはPによって王手がかかっているという前提
       * @param searchNodeLimit 探索するnode数の目安
       * @param lastMove 打ち歩詰めの判定に必要
       */
      ProofDisProof hasEscapeMove(State & state,size_t searchNodeLimit,
				  Move lastMove);
      /**
       * attack側
       * @param record そのノードの CheckHashRecord のデータ
       *   0 以外で渡すと attack の中でテーブルをひかずに利用する
       *   0 で渡すと attack の中で新たにレコードを作った場合そのポインタが帰る
       *   ポインタの参照なので注意
       *   ProofDisProof は record->proofDisProof に格納されて帰る
       * @param parent 親ノードのポインタ。合流チェック用。
       */
      void attack(unsigned int proofLimit, unsigned int disProofLimit, 
		  CheckHashRecord *parent, CheckHashRecord *& record);
      /**
       * 詰みを逃れる手
       * alt(P)による
       * @param record そのノードの CheckHashRecord のデータ
       *   0 以外で渡すと attack の中でテーブルをひかずに利用する
       *   0 で渡すと attack の中で新たにレコードを作った場合そのポインタが帰る
       *   ProofDisProof は record->proofDisProof に格納されて帰る
       */
      void defense(unsigned int proofLimit, unsigned int disProofLimit,
		   CheckHashRecord *parent, CheckHashRecord *& record);

    private:
      /**
       * attack の準備: 初めて訪れる局面で、合流チェック、データ確保、手生成などを行う
       * @param record 呼び出し時は0, 呼び出し後は確保したデータへのポインタ
       * @return true ならlimit over
       */
      bool setUpAttackNode(unsigned int proofLimit, unsigned int disProofLimit, 
		       CheckHashRecord *parent, CheckHashRecord *& record);
      /**
       * defense の準備: 初めて訪れる局面で、合流チェック、データ確保、手生成などを行う
       * @param record 呼び出し時は0, 呼び出し後は確保したデータへのポインタ
       * @return true ならlimit over
       */
      bool setUpDefenseNode(unsigned int proofLimit, unsigned int disProofLimit, 
			CheckHashRecord *parent, CheckHashRecord *& record);

      /** 攻撃側の move を生成し out に書き出す 
       * @return 生成した手の数
       */
      inline size_t generateAttackMoves(Position opKingPosition, 
					CheckMoveList& out,
					CheckMoveList& noPromotionOut) const;
      /** 攻撃側の move に対する cost を計算する */
      void computeAttackCost(Move move, int& proof, int& disproof) const;
      /** 防御側の move に対する cost を計算する */
      inline void computeDefenseCost(Move move, int& proof, int& disproof) const;

      /** 攻撃側の move に対する proofNumber と disProofNumber を予想する */
      void estimateAttackH(Move move, unsigned int& proofNumber, unsigned int& disProofNumber) const;
      /** 防御側の move に対する proofNumber と disProofNumber を予想する */
      inline void estimateDefenseH(Move move, unsigned int& proofNumber, unsigned int& disProofNumber) const;

      /**
       * 攻撃側の moves を一通り眺め，各種(dis)proof number を集計し，最善の手を bestChild に保存する.
       * 
       * @param confluence 手数の短い合流(この経路で読むべきでない場合)があったときにポインタを保存
       * @param 子供の proof number のいい加減な平均
       */
      unsigned int selectBestAttackMove(CheckHashRecord *record,
				unsigned int& currentBestProofNumber,
				unsigned int& currentSecondBestProofNumber,
				unsigned int& currentDisProofNumber,
				unsigned int& currentBestDisProofNumber,
				CheckMoveList::iterator& bestChild);
      /**
       * 防御側の moves を一通り眺め，各種(dis)proof number を集計し，最善の手を bestChild に保存する.
       * 
       * CheckMate を NoEscape よりも優先する => 打歩詰対策
       * @param confluence 手数の短い合流(この経路で読むべきでない場合)があったときにポインタを保存
       */
      void selectBestDefenseMove(CheckHashRecord *record,
				 unsigned int& currentBestDisProofNumber,
				 unsigned int& currentSecondBestDisProofNumber,
				 unsigned int& currentProofNumber,
				 unsigned int& currentBestProofNumber,
				 CheckMoveList::iterator& bestChild);

    public:
      /** @return move 後の玉のまわりの利きのないマス(の予想) */
      int safePositionsAfterAttack(Move attack) const;
      /** @return move 後の玉のまわりの利きのあるマス(の予想) */
      inline int dangerousPositionsAfterDefense(Move defense) const;
    };
  } // namespace checkmate
  using checkmate::CheckmateSearcher;
} // namespace osl
#endif // _CHECKMATE_SEARHCER_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
