/* checkHashRecord.h
 */
#ifndef _CHECKHASHRECORD_H
#define _CHECKHASHRECORD_H

#include "osl/checkmate/proofDisProof.h"
#include "osl/checkmate/checkMoveList.h"
#include "osl/checkmate/checkHashRecordList.h"
#include "osl/move.h"

/** 定義すると局面の優越関係を記憶し，詰/不詰だけでなく証明数を伝播させる */
// #define PROOF_NUMBER_PROPAGATE_BY_DOMINANCE
/** 定義すると局面の優越関係を記憶し，詰/不詰を伝播させる */
// #define CHECK_PROPAGATE_BY_DOMINANCE
#if (defined PROOF_NUMBER_PROPAGATE_BY_DOMINANCE) && (! defined CHECK_PROPAGATE_BY_DOMINANCE)
#  define CHECK_PROPAGATE_BY_DOMINANCE
#endif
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
      CheckMoveList::iterator bestMove;
      /** root からの最短パスの距離 */
      int distance;
      /** 現在探索中のリスト */
      CheckMoveList moves;
      /** 使用した指手リスト 詰んだ後は優越関係で他のノードが内部へのポインタを持つ場合があるので注意 */
      CheckMoveList solvedMoves;
      /** 攻撃側で打歩詰があったときだけ使う，歩飛角の不成の指手リスト */
      CheckMoveList noPromoteMoves;
      /** 守備側で詰があった時だけ使う，歩以外の中合いリスト */
      CheckMoveList interposeMoves;
      /** 深さの浅い子供へのリンク，ループのもと．他の指手が全て詰/不詰の時だけ使用 */
      CheckMoveList upwardMoves;
      /** 親の一つ，合流の検出に使う */
      CheckHashRecord *parent;
      // この辺のbool は後でbit field にすることを試す
      /** 自身で合流の場合真 */
      bool isConfluence;
      /** Loop の開始(==終了)ノードで真 */
      bool isLoopOrigin;
      /** 真なら loop/dag 対策で sum の代わりにmax を取る */
      bool useMaxInsteadOfSum;
      /** 探索中に書き換えられる */
      bool isVisited;
      bool dagOriginFound;
      /** Dag の分岐元探索中の探索番号，ループ検出用 */
      int dagFindingID;
      static int currentDagFindingID;
      /** 優越関係で詰/不詰が分かった場合に記録 */
      CheckHashRecord *finalByDominance;
#ifdef CHECK_PROPAGATE_BY_DOMINANCE
      CheckHashRecordList moreProvableStates, lessProvableStates;
#endif
      CheckHashRecord() 
	: proofDisProof(makeProofDisProof(1,1)),
	  // 1,1 は優越関係が見つからなかった場合の初期値になる
	  distance(0), parent(0), isConfluence(false),
	  isLoopOrigin(false), useMaxInsteadOfSum(false), isVisited(false),
	  dagOriginFound(false), dagFindingID(0), finalByDominance(0)
      {
	bestMove = moves.end();
      }
      bool hasBestMove() const { return bestMove != moves.end(); }
    private:
      void propagateCheckMateRecursive();
      void propagateNoCheckMateRecursive();
    public:
      /** 詰の時に proofDisProof を設定し，さらに優越関係がある局面に伝播 */
      void propagateCheckMate(ProofDisProof pdp=CheckMate)
      {
	assert(getProof(pdp)==0);
	proofDisProof = pdp;
#ifdef CHECK_PROPAGATE_BY_DOMINANCE
	if (! moreProvableStates.empty())
	  propagateCheckMateRecursive();
#endif
      }
      /** 不詰の時に proofDisProof を設定し，さらに優越関係がある局面に伝播 */
      void propagateNoCheckMate(ProofDisProof pdp=NoCheckMate)
      {
	assert(getDisProof(pdp)==0);
	proofDisProof = pdp;
#ifdef CHECK_PROPAGATE_BY_DOMINANCE
	if (! lessProvableStates.empty())
	  propagateNoCheckMateRecursive();
#endif
      }
      void propagateProof(unsigned int proof);
      void propagateDisProof(unsigned int disProof);
      void propagateProofDisProof(unsigned int proof, unsigned int disProof)
      {
	proofDisProof = makeProofDisProof(proof, disProof);
#ifdef CHECK_PROPAGATE_BY_DOMINANCE
	if (proof == 0)
	{
	  propagateCheckMate(proofDisProof);
	}
	else if (disProof == 0)
	{
	  propagateNoCheckMate(proofDisProof);
	}
#  ifdef PROOF_NUMBER_PROPAGATE_BY_DOMINANCE
	else
	{
	  propagateProof(proof);
	  propagateDisProof(disProof);
	}
#  endif
#endif
      }
      /** origin --> ... --> this --> origin というloop に印をつける */
      void markLoop(CheckHashRecord *origin)
      {
	/** loop を探す長さのlimit 無限ループのとりあえずの対策
	 * 本当に必要かどうかは後で追求 */
	const int maxTraverse = 100;
	if (origin->isLoopOrigin && useMaxInsteadOfSum)
	  return;
	useMaxInsteadOfSum = true;
	origin->useMaxInsteadOfSum = true;
	origin->isLoopOrigin = true;
	assert(this != origin);
	assert(parent);
	CheckHashRecord *cur = this->parent;
	int traverse=0;
	while (cur != origin)
	{
	  assert(! cur->finalByDominance);
	  if (! cur)		// kisenCheckMate の2題目でおこる後回し
	    return;
	  assert(cur);
	  cur->useMaxInsteadOfSum = true;
	  cur = cur->parent;
	  if (++traverse > maxTraverse)
	    return;
	}
      }
    private:
      CheckHashRecord *grandParentOfDag(bool isAttackNode, int ID);
    public:
      /** 共通の分岐元を調べる (長井論文参照)
       * - 合流直前が受方の場合:
       *   ORノードでは常に親を辿り，ANDノードでは証明数が親と一致する場合たどる
       * - 合流直前が攻方の場合:
       *   ANDノードでは常に親を辿り，ORノードでは反証数が親と一致する場合たどる
       *   (ここで and/or は攻方の立場のもの)
       * @return 見つからなければ 0
       */
      CheckHashRecord *findDagOrigin(CheckHashRecord *other, bool isAttackNode);

      /** 親が等しいことを確認 */
      void confirmParent(CheckHashRecord *parent, int distance, bool isAttackNode)
      {
	if ((this->parent != parent) && parent)
	{
	  // root の時は this->parent == 0 で呼ばれる
#if 0
	  // 合流対策は問題によって効果/逆効果があるので統計を取ってから
	  /** 合流を気にするlimit */
	  const unsigned int disProofTolerance=100;
	  const unsigned int proofTolerance=10;
	  if ((isAttackNode
	       ? (getProof(proofDisProof) > proofTolerance)
	       : (getDisProof(proofDisProof) > disProofTolerance))
	      && (! dagOriginFound))
	  {
	    CheckHashRecord *origin 
	      = parent->findDagOrigin(this->parent, ! isAttackNode);
	    if (origin)
	    {
	      dagOriginFound = true;
	      origin->useMaxInsteadOfSum = true;
	    }
	  }
#endif
	  isConfluence = true;
	  this->parent = parent;	// 上書き
	  this->distance = std::min(distance, this->distance);
	}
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
