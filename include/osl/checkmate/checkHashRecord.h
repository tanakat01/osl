/* checkHashRecord.h
 */
#ifndef _CHECKHASHRECORD_H
#define _CHECKHASHRECORD_H

#include "osl/checkmate/proofDisProof.h"
#include "osl/checkmate/checkMoveList.h"
#include "osl/checkmate/checkHashRecordList.h"
#include "osl/checkmate/checkAssert.h"
#include "osl/move.h"

/** 定義すると局面の優越関係を記憶し，詰/不詰を伝播させる */
#define CHECK_PROPAGATE_BY_DOMINANCE
/** 定義すると局面の優越関係を記憶し，詰/不詰だけでなく証明数を伝播させる */
// #define PROOF_NUMBER_PROPAGATE_BY_DOMINANCE
#if (defined PROOF_NUMBER_PROPAGATE_BY_DOMINANCE) && (! defined CHECK_PROPAGATE_BY_DOMINANCE)
#  define CHECK_PROPAGATE_BY_DOMINANCE
#endif
/**
 * 内部ノードの再展開抑制のための大きめの閾値 (Kishimoto2003?)
 */
// #define CHECK_EXTRA_LIMIT

/**
 * サイクル対策 (Kishimoto2003)
 */
#define CHECK_DELAY_UPWARDS

namespace osl
{
  namespace checkmate
  {
    class CheckMove;  
    /** 
     * 詰将棋でノードごとにテーブルに保持するデータ
     */
    struct CheckHashRecord
    {
      ProofDisProof proofDisProof;
      /** 詰の場合の詰ます手 finalByDominance の場合、別のノードの (solved)moves を指す場合がある*/
      CheckMove *bestMove;
      /** root からの最短パスの距離 */
      int distance;
      /** 現在探索中のリスト */
      CheckMoveList moves;
      /** 
       * 手番に*否定的*な結果が判明した指手リスト.
       * 優越関係で他のノードが内部へのポインタを持つ場合がある(?)
       */
      CheckMoveList solvedMoves;
      /** solvedMoves の中で最も都合が良い結果 */
      ProofDisProof bestResultInSolved;
      /** 歩飛角の不成の指手. 攻撃側で打歩詰があったときだけ使う. */
      CheckMoveList noPromoteMoves;
      /** 歩以外の中合いリスト. 守備側で詰があった時だけ使う， */
      CheckMoveList interposeMoves;
      /** 深さの浅い子供へのリンク.
       * ループなどのもと．他の指手が全て詰/不詰の時だけ使用 */
      CheckMoveList upwardMoves;
      /** 親の一つ，合流の検出に使う */
      CheckHashRecord *parent;
      // この辺のbool は後でbit field にすることを試す
      /** 自身で合流の場合真 */
      bool isConfluence;
      /** 真なら sum の代わりにmax を取る (loop/dag 対策) */
      bool useMaxInsteadOfSum;
      /** 探索中に書き換えられる */
      bool isVisited;
      /** 優越関係で詰/不詰が分かった場合に記録 */
      CheckHashRecord *finalByDominance;
// #ifdef CHECK_PROPAGATE_BY_DOMINANCE
      CheckHashRecordList moreProvableStates, lessProvableStates;
// #endif
      /** proofDisProof の初期値. 優越関係が見つかったら上書きされる */
      static ProofDisProof initialProofDisProof() 
      {
	return makeProofDisProof(1,1);
      }
      CheckHashRecord() 
	: proofDisProof(initialProofDisProof()), bestMove(0),
	  distance(0), bestResultInSolved(BottomPdp),
	  parent(0), isConfluence(false),
	  useMaxInsteadOfSum(false), isVisited(false),
	  finalByDominance(0)
      {
      }
      ~CheckHashRecord();
      bool hasBestMove() const { return bestMove; }
      CheckMove* getBestMove()
      {
	check_assert(hasBestMove());
	return bestMove;
      }
      const CheckMove* getBestMove() const
      {
	check_assert(hasBestMove());
	return bestMove;
      }
      bool needMoveGeneration() const
      {
	return moves.empty() && solvedMoves.empty();
      }
      unsigned int add(unsigned int a, unsigned int b)
      {
	const unsigned int result = (useMaxInsteadOfSum) ? std::max(a,b) : a+b;
	check_assert(result >= a);
	check_assert(result >= b);
	return result;
      }
    private:
      void propagateCheckMateRecursive();
      void propagateNoCheckMateRecursive();
    public:
      /** 詰の時に proofDisProof を設定し，さらに優越関係がある局面に伝播 */
      template <bool Propagate>
      void propagateCheckMate(ProofDisProof pdp)
      {
	check_assert(getProof(pdp)==0);
	proofDisProof = pdp;
	if (Propagate && (! moreProvableStates.empty()))
	  propagateCheckMateRecursive();
      }
      void propagateCheckMate(ProofDisProof pdp)
      {
#ifdef CHECK_PROPAGATE_BY_DOMINANCE
	const bool prop = true;
#else
	const bool prop = false;
#endif
	propagateCheckMate<prop>(pdp);
      }
      /** 不詰の時に proofDisProof を設定し，さらに優越関係がある局面に伝播 */
      template <bool Propagate>
      void propagateNoCheckMate(ProofDisProof pdp)
      {
	check_assert(getDisProof(pdp)==0);
	proofDisProof = pdp;
	if (Propagate && (pdp != LoopDetection)
	    && (! lessProvableStates.empty()))
	  propagateNoCheckMateRecursive();
      }
      void propagateNoCheckMate(ProofDisProof pdp)
      {
#ifdef CHECK_PROPAGATE_BY_DOMINANCE
	const bool prop = true;
#else
	const bool prop = false;
#endif
	propagateNoCheckMate<prop>(pdp);
      }
      void propagateProof(unsigned int proof);
      void propagateDisProof(unsigned int disProof);
      void propagateProofDisProof(unsigned int proof, unsigned int disProof)
      {
	check_assert(proof && disProof);
	proofDisProof = makeProofDisProof(proof, disProof);
#ifdef PROOF_NUMBER_PROPAGATE_BY_DOMINANCE
	propagateProof(proof);
	propagateDisProof(disProof);
#endif
      }
    public:
      /** 親が等しいことを確認 */
      void confirmParent(CheckHashRecord *parent, bool isAttackNode)
      {
	check_assert(this->parent && parent);
	if (this->parent != parent)
	{
	  isConfluence = true;
	  this->parent = parent;	// 上書き
	  this->distance = std::min(parent->distance+1, this->distance);
	}
      }
      /**
       * 攻撃側の moves を一通り眺め，各種(dis)proof number を集計し，最善の手を bestChild に保存する.
       * 
       * - NoEscape より CheckMate を選ぶ
       * @return 反証されていない子供の proof number のだいたいの平均
       */
      unsigned int selectBestAttackMove(unsigned int& currentBestProofNumber,
					unsigned int& currentSecondBestProofNumber,
					unsigned int& currentDisProofNumber,
					unsigned int& currentBestDisProofNumber,
					CheckMoveList::iterator& bestChild);
      // TODO: かっこ悪いので何とかする
      unsigned int selectBestAttackMoveMain(unsigned int& currentBestProofNumber,
					    unsigned int& currentSecondBestProofNumber,
					    unsigned int& currentDisProofNumber,
					    unsigned int& currentBestDisProofNumber,
					    CheckMoveList::iterator& bestChild);
      /**
       * 防御側の moves を一通り眺め，各種(dis)proof number を集計し，最善の手を bestChild に保存する.
       * 
       * finalでない時，proof number が同じならdisproof number が小さい方を選ぶ
       * - CheckMate より NoEscape を選ぶ (打歩詰の可能性があるから)
       * @param confluence 手数の短い合流(この経路で読むべきでない場合)があったときにポインタを保存
       * @return 証明されていない子供の disProof number のだいたいの平均
       */
      unsigned int selectBestDefenseMove(unsigned int& currentBestDisProofNumber,
					 unsigned int& currentSecondBestDisProofNumber,
					 unsigned int& currentProofNumber,
					 unsigned int& currentBestProofNumber,
					 CheckMoveList::iterator& bestChild);
      // TODO: かっこ悪いので何とかする
      unsigned int selectBestDefenseMoveMain(unsigned int& currentBestDisProofNumber,
					     unsigned int& currentSecondBestDisProofNumber,
					     unsigned int& currentProofNumber,
					     unsigned int& currentBestProofNumber,
					     CheckMoveList::iterator& bestChild);
      /** @param dumpDepth 1 以上の時に bestMove を再帰的にdumpする. */
      void dump(std::ostream& os, int dumpDepth) const; 
      void dump(int dumpDepth=1) const; 

      void updateBestResultInSolvedAttack(const ProofDisProof& pdp)
      {
	bestResultInSolved = betterForAttack(bestResultInSolved, pdp);
      }
      void updateBestResultInSolvedDefense(const ProofDisProof& pdp)
      {
	bestResultInSolved = betterForDefense(bestResultInSolved, pdp);
      }
      /**
       * p を solvedMoves に移動する．
       * @param 攻方
       */
      void addToSolved(CheckMoveList::iterator& p, const ProofDisProof& pdp,
		       bool isAttack)
      {
	check_assert(std::find(moves.begin(), moves.end(), *p) != moves.end());
	check_assert(isFinal(pdp));
	check_assert(isFinal(p->record->proofDisProof));
	if (isAttack)
	  updateBestResultInSolvedAttack(pdp);
	else
	  updateBestResultInSolvedDefense(pdp);
	solvedMoves.splice(solvedMoves.begin(), moves, p);
      }
      void addToSolvedInAttack(CheckMoveList::iterator& p, 
			       const ProofDisProof& pdp)
      {
	addToSolved(p, pdp, true);
      }
      void addToSolvedInDefense(CheckMoveList::iterator& p, 
				const ProofDisProof& pdp)
      {
	addToSolved(p, pdp, false);
      }
    };

  } // namespace checkmate

  using checkmate::CheckHashRecord;
} // namespace osl

#endif /* _CHECKHASHRECORD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
